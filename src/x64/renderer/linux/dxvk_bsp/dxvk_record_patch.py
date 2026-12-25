#!/usr/bin/env python3
# dxvk_record_patch.py SRC_DIR : patch a DXVK 3.2.1 source tree so that the D3D11 immediate context can take Vulkan commands of our own IN ORDER with the
# game's draws (look_dlss 24.12, DLSS): ID3D11VkExtContextBSP::RecordCommandsBSP(images, callback). The callback runs on DXVK's own command thread, on
# DXVK's command buffer, between the draws before and after the call. Before, NGX went through IDXGIVkInteropDevice::FlushRenderingCommands, which waits
# until DXVK's command thread has worked off the whole frame, and then its own vkQueueSubmit: 6 ms of the game's thread every frame (3080 and 2080 Ti).
# The device's descriptor heap (VK_EXT_descriptor_heap: NVIDIA 595.84 and later) is swapped for the driver's own round the callback, as DXVK's own
# launchCuKernelNVX does: NGX's kernels read the driver's heap; with DXVK's still bound the card hangs (Xid 109, VK_ERROR_DEVICE_LOST after 3 frames).
# Nothing of stock DXVK's behaviour changes when the call is not used. Idempotent.
import pathlib, sys
R = pathlib.Path(sys.argv[1]) / 'src'
def patch(rel, pairs):
    f = R / rel; s = f.read_text()
    for old, new in pairs:
        assert s.count(old) == 1, 'anchor in %s is there %d times: %r' % (rel, s.count(old), old[:90])
        s = s.replace(old, new)
    f.write_text(s); print('patched', f)
if 'ID3D11VkExtContextBSP' in (R / 'd3d11/d3d11_interfaces.h').read_text():
    print('already patched'); sys.exit(0)

patch('d3d11/d3d11_interfaces.h', [
('''/**
 * \\brief Frame reports used for Reflex interop
 */
''', '''/**
 * \\brief BSP: Vulkan commands of the application, recorded in order with the D3D11 commands
 *
 * RecordCommandsBSP makes the images ready (layout GENERAL, all earlier writes visible), then calls pfn on
 * the command thread with the command buffer to record into. Images with their bit in writeMask are written.
 * cookie names the image for as long as it lives (for a cache of views). user must live until pfn was called.
 */
struct BSP_VK_IMAGE {
  VkImage image; VkFormat format; VkExtent3D extent; VkImageAspectFlags aspects; uint64_t cookie;
};
typedef void (*PFN_BSP_RECORD)(void* user, VkCommandBuffer cmd, const BSP_VK_IMAGE* images, uint32_t count);

MIDL_INTERFACE("5b1f8d2e-93c4-4a57-8d10-6e2a7c94b1f3")
ID3D11VkExtContextBSP : public ID3D11VkExtContext1 {

  virtual HRESULT STDMETHODCALLTYPE RecordCommandsBSP(
          uint32_t                count,
          ID3D11Resource* const*  ppTextures,
          uint32_t                writeMask,
          PFN_BSP_RECORD          pfn,
          void*                   user) = 0;
};


/**
 * \\brief Frame reports used for Reflex interop
 */
'''),
('__CRT_UUID_DECL(ID3D11VkExtContext1,       0x874b09b2,0xae0b,0x41d8,0x84,0x76,0x5f,0x3b,0x7a,0x0e,0x87,0x9d);\n',
 '__CRT_UUID_DECL(ID3D11VkExtContext1,       0x874b09b2,0xae0b,0x41d8,0x84,0x76,0x5f,0x3b,0x7a,0x0e,0x87,0x9d);\n'
 '__CRT_UUID_DECL(ID3D11VkExtContextBSP,     0x5b1f8d2e,0x93c4,0x4a57,0x8d,0x10,0x6e,0x2a,0x7c,0x94,0xb1,0xf3);\n'),
])
patch('d3d11/d3d11_context.cpp', [
('     || riid == __uuidof(ID3D11VkExtContext1)) {', '     || riid == __uuidof(ID3D11VkExtContext1)\n     || riid == __uuidof(ID3D11VkExtContextBSP)) {'),
])
patch('d3d11/d3d11_context_ext.h', [
('class D3D11DeviceContextExt : public ID3D11VkExtContext1 {\n    \n  public:\n',
 'class D3D11DeviceContextExt : public ID3D11VkExtContextBSP {\n    \n  public:\n\n'
 '    HRESULT STDMETHODCALLTYPE RecordCommandsBSP(\n            uint32_t                count,\n            ID3D11Resource* const*  ppTextures,\n'
 '            uint32_t                writeMask,\n            PFN_BSP_RECORD          pfn,\n            void*                   user);\n'),
])
patch('d3d11/d3d11_context_ext.cpp', [
('  template class D3D11DeviceContextExt<D3D11DeferredContext>;\n', '''  template<typename ContextType>
  HRESULT STDMETHODCALLTYPE D3D11DeviceContextExt<ContextType>::RecordCommandsBSP(
          uint32_t                count,
          ID3D11Resource* const*  ppTextures,
          uint32_t                writeMask,
          PFN_BSP_RECORD          pfn,
          void*                   user) {
    D3D10DeviceLock lock = m_ctx->LockContext();
    std::vector<Rc<DxvkImage>> images;

    if (!pfn || count > 32u)
      return E_INVALIDARG;

    for (uint32_t i = 0; i < count; i++) {
      auto texture = ppTextures[i] ? GetCommonTexture(ppTextures[i]) : nullptr;

      if (!texture || !texture->HasImage())
        return E_INVALIDARG;

      images.push_back(texture->GetImage());
    }

    m_ctx->AddCost(GpuCostEstimate::Dispatch);

    m_ctx->EmitCs([cImages = std::move(images), cWrite = writeMask, cFn = pfn, cUser = user] (DxvkContext* ctx) {
      ctx->recordExternalBSP(cImages, cWrite, [&] (VkCommandBuffer cmd) {
        std::vector<BSP_VK_IMAGE> list;

        for (const auto& i : cImages)
          list.push_back({ i->handle(), i->info().format, i->info().extent, i->formatInfo()->aspectMask, i->cookie() });

        cFn(cUser, cmd, list.data(), uint32_t(list.size()));
      });
    });

    for (uint32_t i = 0; i < count; i++)
      m_ctx->TrackResourceSequenceNumber(ppTextures[i]);

    return S_OK;
  }


  template class D3D11DeviceContextExt<D3D11DeferredContext>;
'''),
])
patch('dxvk/dxvk_context.h', [
('''      const std::vector<std::pair<Rc<DxvkImage>, DxvkAccessFlags>>& images);
''', '''      const std::vector<std::pair<Rc<DxvkImage>, DxvkAccessFlags>>& images);

    /**
     * \\brief BSP: lets the application record into the current command buffer
     *
     * All images are in GENERAL and synchronized; the driver's own descriptor heap is bound.
     */
    void recordExternalBSP(
      const std::vector<Rc<DxvkImage>>& images,
            uint32_t                    writeMask,
      const std::function<void (VkCommandBuffer)>& fn);
'''),
])
patch('dxvk/dxvk_context.cpp', [
('''    m_cmd->cmdLaunchCuKernel(nvxLaunchInfo);
  }
''', '''    m_cmd->cmdLaunchCuKernel(nvxLaunchInfo);
  }


  void DxvkContext::recordExternalBSP(
    const std::vector<Rc<DxvkImage>>& images,
          uint32_t                    writeMask,
    const std::function<void (VkCommandBuffer)>& fn) {
    this->endCurrentPass(true);

    std::vector<DxvkResourceAccess> accessBatch;

    for (size_t i = 0u; i < images.size(); i++) {
      accessBatch.emplace_back(*images[i], images[i]->getAvailableSubresources(), VK_IMAGE_LAYOUT_GENERAL,
        VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT, (writeMask & (1u << i))
          ? VK_ACCESS_2_MEMORY_READ_BIT | VK_ACCESS_2_MEMORY_WRITE_BIT : VK_ACCESS_2_MEMORY_READ_BIT, false);
    }

    syncResources(DxvkCmdBuffer::ExecBuffer, accessBatch.size(), accessBatch.data());

    // Same reason as in launchCuKernelNVX: external code expects the
    // descriptor heap which the driver manages for legacy descriptor sets
    if (m_features.test(DxvkContextFeature::DescriptorHeap)) {
      VkBindDescriptorSetsInfo bindInfo = { VK_STRUCTURE_TYPE_BIND_DESCRIPTOR_SETS_INFO };
      bindInfo.stageFlags = VK_SHADER_STAGE_COMPUTE_BIT;

      m_cmd->cmdBindDescriptorSets(DxvkCmdBuffer::ExecBuffer, &bindInfo);
      m_cmd->invalidateDescriptorHeapBinding();
    }

    fn(m_cmd->getExecBufferBSP());

    // Go on in new command buffers: nothing the external code bound is left
    this->splitCommands();
  }
'''),
])
patch('dxvk/dxvk_cmdlist.h', [
('''    void invalidateDescriptorHeapBinding() {''', '''    VkCommandBuffer getExecBufferBSP() {
      m_cmd.execCommands = true;   // else a buffer with nothing but our commands is dropped
      return getCmdBuffer();
    }

    void invalidateDescriptorHeapBinding() {'''),
])
