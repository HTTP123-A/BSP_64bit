# dlss_linux_check.py - DLSS on Linux: NGX records into DXVK's Vulkan device (look_dlss 24/12). Text checks, no compiler, no game.
#   python -B tools/checks/dlss_linux_check.py              exit 1 = a fault
#   python -B tools/checks/dlss_linux_check.py --selftest   the check, then each plant (one change in an in-memory copy): every plant must be CAUGHT
# Fault classes:
#   heap    NGX commands recorded while DXVK's VK_EXT_descriptor_heap heap is bound hang the card (Xid 109, VK_ERROR_DEVICE_LOST after 3 frames; NVIDIA
#           595.84 and later): the driver's heap must be bound first, on our own command buffers (begin) and in DXVK's stream (recordExternalBSP), and
#           DXVK's own must come back after the callback
#   abi     the host and the DXVK patch each declare ID3D11VkExtContextBSP / BSP_VK_IMAGE: another field, method order or id = a call into nowhere
#   order   the object vectors are drawn in batches (one pass a frame): they must be flushed before the sea, before a depth clear of the scene, before
#           their buffers change and at the resolve, else moving ships get no vectors or those of another frame
#   late    in DXVK's stream NGX answers a frame late: only the evaluations NGX confirmed (good) may say that DLSS runs, else a DLSS that fails every frame
#           stays on for the session and every other frame shows a picture nobody wrote
#   build   dxvk_bsp_build.sh applies the patch, fails when it does not apply, and rebuilds when it changes
import os, re, sys
R = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..'))
H = 'src/x64/renderer/src/host_dx11/'; X = 'src/x64/renderer/linux/dxvk_bsp/'
FILES = dict(ngx=H + 'temporal/dlss_ngx.inl', host=H + 'bsp_r4host.cpp', temporal=H + 'bsp_r4host_temporal.inl', patch=X + 'dxvk_record_patch.py', build=X + 'dxvk_bsp_build.sh')
code = lambda s: re.sub(r'\s+', ' ', re.sub(r'//[^\n]*', '', s))
def body(s, head):   # the text of the function whose head is given (to the matching brace)
    i = s.find(head)
    if i < 0: return ''
    j = s.index('{', i + len(head) - 1); n = 0
    for k in range(j, len(s)):
        n += (s[k] == '{') - (s[k] == '}')
        if n == 0: return s[j:k + 1]
    return ''
def order(b, *w):    # all words there, in this order
    at = -1
    for x in w:
        at = b.find(x, at + 1)
        if at < 0: return False
    return True
def check(t):
    e = []; ngx = code(t['ngx'])
    if not order(body(ngx, 'VkCommandBuffer begin() {'), 'BeginCommandBuffer(', 'driverHeap(', 'return cmd[slot]'): e.append('heap: begin() gives a command buffer to NGX without driverHeap()')
    if not order(body(ngx, 'void driverHeap(VkCommandBuffer c) {'), 'if (!heap) return;', 'CmdBindDescriptorSets2(c, &b)'): e.append('heap: driverHeap() no longer binds the driver\'s heap')
    for m in re.finditer(r'NGX_VULKAN_(?:CREATE|EVALUATE)_DLSS\w*\(\s*(?:vd, )?(\w+)', ngx):   # c = begin() or run()'s argument
        if m[1] != 'c': e.append('heap: %s records into %s, not into the buffer of begin() / the stream' % (m[0], m[1]))
    if len(re.findall(r'NGX_VULKAN_EVALUATE_DLSS', ngx)) != 1: e.append('heap: more than one place evaluates DLSS on Vulkan (all must go through run())')
    rec = body(code(t['patch']), 'void DxvkContext::recordExternalBSP(')
    if len(re.findall(r'\bfn\(', rec)) != 1: e.append('heap: recordExternalBSP calls back %d times, want once' % len(re.findall(r'\bfn\(', rec)))
    if not order(rec, 'endCurrentPass(true)', 'syncResources(', 'cmdBindDescriptorSets(', 'invalidateDescriptorHeapBinding()', 'fn(', 'splitCommands()'): e.append('heap: recordExternalBSP does not sync, bind the driver\'s heap, mark DXVK\'s as gone, call back and go on in new command buffers, in this order')
    un = lambda s: re.sub(r'\s+', ' ', s).replace('( ', '(').strip()
    for what, rx in (('struct BSP_VK_IMAGE', r'struct BSP_VK_IMAGE \{(.*?)\};'), ('PFN_BSP_RECORD', r'typedef void \(\*PFN_BSP_RECORD\)\((.*?)\);'),
                     ('RecordCommandsBSP', r'virtual HRESULT STDMETHODCALLTYPE RecordCommandsBSP\((.*?)\) = 0;'), ('interface id', r'MIDL_INTERFACE\("([0-9a-f-]+)"\)\s*ID3D11VkExtContextBSP')):
        a, b = re.search(rx, t['ngx'], re.S), re.search(rx, t['patch'], re.S)
        if not a or not b or un(a[1]) != un(b[1]): e.append('abi: %s differs between dlss_ngx.inl and dxvk_record_patch.py' % what)
    uu = lambda s: (re.search(r'__CRT_UUID_DECL\(ID3D11VkExtContextBSP,\s*([^)]*)\)', s) or [0, ''])[1].replace(' ', '')
    if not uu(t['ngx']) or uu(t['ngx']) != uu(t['patch']): e.append('abi: __CRT_UUID_DECL(ID3D11VkExtContextBSP) differs')
    meth = re.findall(r'virtual \w+ STDMETHODCALLTYPE (\w+)\(', body(ngx, 'ID3D11VkExtContextBSP : public IUnknown {'))
    if meth != ['MultiDrawIndirect', 'MultiDrawIndexedIndirect', 'MultiDrawIndirectCount', 'MultiDrawIndexedIndirectCount', 'SetDepthBoundsTest', 'SetBarrierControl', 'LaunchCubinShaderNVX', 'RecordCommandsBSP']:
        e.append('abi: the methods before RecordCommandsBSP are not those of DXVK 3.2.1\'s ID3D11VkExtContext + 1: %s' % meth)
    host, tm = code(t['host']), code(t['temporal'])
    for head, call in (('static void execDrawIdx(const DrawIdxRec& d) {', 'tmp::beforeDrawIdx()'), ('static void doClear(', 'tmp::beforeDepthClear()')):
        if call not in body(host, head): e.append('order: %s) does not call %s' % (head.split('(')[0], call))
    if not re.search(r'UploadBufRec\*\)p; Res\* r = res\(b\.id\); if \(r && r->objPend && tmpOn\(\)\) tmp::beforeUpload\(r\);', host): e.append('order: a buffer upload does not call tmp::beforeUpload()')
    for f in ('void beforeDrawIdx() {', 'void beforeDepthClear() {', 'void beforeUpload(const Res* r) {'):
        if 'objFlush();' not in body(tm, f): e.append('order: %s) does not flush the object vectors' % f.split('(')[0])
    if not re.search(r'g_resolvedFrame = g_frame; g_out = nullptr; objFlush\(\);', tm): e.append('order: the resolve does not flush the object vectors')
    if 'if (NVSDK_NGX_FAILED(q)) d.streamErr = (uint32_t)q; else d.good++;' not in body(ngx, 'static void record('): e.append('late: record() does not count what NGX confirmed (good), or counts failures too')
    if len(re.findall(r'\bgood\+\+', ngx)) != 3 or len(re.findall(r'if \(NVSDK_NGX_SUCCEED\(r\)\) good\+\+;', ngx)) != 2: e.append('late: good is counted without an answer of NGX')
    ev = body(tm, 'static ID3D11ShaderResourceView* dlssEvaluate(')
    if not re.search(r'if \(watch\.giveUp\(g_dlss\.feature != nullptr, g_dlss\.good\)\) \{ g_dlssFailed = true;', ev): e.append('late: dlssEvaluate() does not give DLSS up by what NGX confirmed (DlssWatch)')
    if '!g_dlssOnLogged && g_dlss.good' not in ev: e.append('late: "DLSS on" is logged before NGX confirmed a frame')
    b = t['build']
    if not re.search(r'key=\$\(cat [^)]*dxvk_record_patch\.py', b): e.append('build: a changed dxvk_record_patch.py does not rebuild DXVK')
    if not re.search(r'dxvk_record_patch\.py \$B/src > /dev/null \|\| \{ echo "DXVK_BSP FAILED', b): e.append('build: a patch that does not apply does not stop the build')
    return e
PLANTS = [('begin() without the driver heap', 'ngx', 'barrier(cmd[slot]); driverHeap(cmd[slot]);', 'barrier(cmd[slot]);', 'heap'),
          ('driverHeap() does nothing', 'ngx', 'CmdBindDescriptorSets2(c, &b);', '', 'heap'),
          ('the stream callback before the heap is swapped', 'patch', 'this->endCurrentPass(true);\n\n    std::vector<DxvkResourceAccess> accessBatch;', 'this->endCurrentPass(true); fn(m_cmd->getExecBufferBSP());\n\n    std::vector<DxvkResourceAccess> accessBatch;', 'heap'),
          ('DXVK not told that its heap is gone', 'patch', '      m_cmd->invalidateDescriptorHeapBinding();\n    }\n\n    fn(', '    }\n\n    fn(', 'heap'),
          ('a new field on one side only', 'ngx', 'uint64_t cookie; };', 'uint64_t cookie; uint32_t mips; };', 'abi'),
          ('another method in front', 'ngx', '    virtual void STDMETHODCALLTYPE SetBarrierControl(UINT) = 0;\n', '', 'abi'),
          ('no flush before a depth clear', 'host', 'tmp::beforeDepthClear();', ';', 'order'),
          ('no flush at the resolve', 'temporal', 'g_out = nullptr; objFlush();', 'g_out = nullptr;', 'order'),
          ('failed evaluations counted as good', 'ngx', 'd.streamErr = (uint32_t)q; else d.good++;', 'd.streamErr = (uint32_t)q; d.good++;', 'late'),
          ('DLSS given up by the frames shown', 'temporal', 'watch.giveUp(g_dlss.feature != nullptr, g_dlss.good)', '!g_dlss.feature || g_dlssFrames == 0', 'late'),
          ('the build forgets the patch in its key', 'build', 'dxvk_record_patch.py $H/dxvk_bsp_build.sh', 'dxvk_bsp_build.sh', 'build')]
def main():
    t = {k: open(os.path.join(R, f), encoding='utf-8', errors='replace').read().replace('\r\n', '\n') for k, f in FILES.items()}
    e = check(t)
    for x in e: print('FAULT', x)
    if '--selftest' in sys.argv:
        for name, f, a, b, want in PLANTS:
            if a not in t[f]: print('PLANT %s: NOT APPLIED (text not found)' % name); e.append(name); continue
            hit = [x for x in check(dict(t, **{f: t[f].replace(a, b)})) if x.startswith(want + ':') and x not in e]
            print('PLANT %s: %s' % (name, 'CAUGHT (%s)' % hit[0] if hit else 'MISSED'))
            if not hit: e.append(name)
    print('dlss_linux_check: %s' % ('FAIL' if e else 'OK')); return 1 if e else 0
if __name__ == '__main__': sys.exit(main())
