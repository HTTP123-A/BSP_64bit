// vfsa_r4_8_vfs_game.inc - round 4 worker 8 (vfs): x86 entries fn 180-199. CHUA THU trong game.
// std::length_error / out_of_range of the tree insert / erase: tested BEFORE VFSA_ENTER (no PcScope alive), then a
// plain noinline noreturn function throws through the exe (same scheme as vfsa32_throw_bad_alloc, round 3).
extern "C" __declspec(noinline, noreturn) void __cdecl vfsa32_w8_throw(const u32* k) { Game32Env e; w8::throw_logic(e, k[0], k[1], k[2], k[3]); __assume(0); }
extern "C" void __fastcall vfsa32_vfs_append_unique_name_be0fc0(u32 s, u32, u32 a0, u32 a1) { VFSA_ENTER(180); Game32Env e; w8::append_unique_name_be0fc0(e, s, a0, a1); }
extern "C" void __fastcall vfsa32_storage_read_archive_bd3ec0(u32 s, u32) { VFSA_ENTER(181); Game32Env e; w8::storage_read_archive_bd3ec0(e, s); }
extern "C" void __fastcall vfsa32_vfsmgr_destroy_be1f60(u32 s, u32) { VFSA_ENTER(182); Game32Env e; w8::vfsmgr_destroy_be1f60(e, s); }
extern "C" void __fastcall vfsa32_mpak_append_filtered_bb5f40(u32 s, u32, u32 a0, u32 a1, u32 a2, u32 a3) { VFSA_ENTER(183); Game32Env e; w8::mpak_append_filtered_bb5f40(e, s, a0, a1, a2, a3); }
extern "C" u32 __fastcall vfsa32_filestore_construct_be7fa0(u32 s, u32) { VFSA_ENTER(184); Game32Env e; return w8::filestore_construct_be7fa0(e, s); }
extern "C" u32 __fastcall vfsa32_pending_insert_be6ee0(u32 s, u32, u32 a0, u32 a1, u32 a2, u32 a3) { if (*(volatile u32*)(uintptr_t)(s + 8) >= 0x15555554u) vfsa32_w8_throw(w8::kTooLong); VFSA_ENTER(185); Game32Env e; return w8::pending_insert_be6ee0(e, s, a0, a1, a2, a3); }
extern "C" void __fastcall vfsa32_mpkg_append_filtered_bb97b0(u32 s, u32, u32 a0, u32 a1, u32 a2, u32 a3) { VFSA_ENTER(186); Game32Env e; w8::mpkg_append_filtered_bb97b0(e, s, a0, a1, a2, a3); }
extern "C" void __fastcall vfsa32_vfs_log_opened_bde9c0(u32 s, u32, u32 a0, u32 a1, u32 a2) { VFSA_ENTER(187); Game32Env e; w8::vfs_log_opened_bde9c0(e, s, a0, a1, a2); }
extern "C" u32 __fastcall vfsa32_resident_erase_be6760(u32 s, u32, u32 a0, u32 a1, u32 a2) { if (*(volatile u8*)(uintptr_t)(a2 + 0x19)) vfsa32_w8_throw(w8::kBadIter); VFSA_ENTER(188); Game32Env e; return w8::resident_erase_be6760(e, s, a0, a1, a2); }
extern "C" void __fastcall vfsa32_pak_leave_block_bb5910(u32 s, u32, u32 a0) { VFSA_ENTER(189); Game32Env e; w8::pak_leave_block_bb5910(e, s, a0); }
extern "C" void __fastcall vfsa32_savestorage_finalize_bd4a70(u32 s, u32) { VFSA_ENTER(190); Game32Env e; w8::savestorage_finalize_bd4a70(e, s); }
extern "C" u32 __fastcall vfsa32_mount_erase_be0080(u32 s, u32, u32 a0, u32 a1, u32 a2) { if (*(volatile u8*)(uintptr_t)(a2 + 0x21)) vfsa32_w8_throw(w8::kBadIter); VFSA_ENTER(191); Game32Env e; return w8::mount_erase_be0080(e, s, a0, a1, a2); }
extern "C" u32 __fastcall vfsa32_streambuf_xsgetn_98e6d0(u32 s, u32, u32 a0, u32 a1, u32 a2) { VFSA_ENTER(192); Game32Env e; return w8::streambuf_xsgetn_98e6d0(e, s, a0, a1, a2); }
extern "C" void __fastcall vfsa32_archive_emit_value_bd7f50(u32 /*ecx unused*/, u32, u32 a0, u32 a1) { VFSA_ENTER(193); Game32Env e; w8::archive_emit_value_bd7f50(e, a0, a1); }
