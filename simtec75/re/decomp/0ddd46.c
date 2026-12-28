// nvm_load_idle_floor @ 0ddd46  (92 bytes)

/* restore the NV idle-target floors 0xE774 and 0xE772 from adaptive +0x4AA / +0x4AC (0x0ddd56); if
   reset bit 0xE776.8 or either value > 0x5D0 (1488 rpm) recompute from calibration
   (idle_floor_from_cal 0df97a) and 0 them if still too high. 0xE77A = 0. From nvm_app_restore_all
   (0dcc36) and nvm_store_all (0df7d4) */

void nvm_load_idle_floor(void)

{
  v_idle_floor_nv = *(ushort *)(v_nvm_blk_base + 0x4aa);
  v_idle_floor_auto_gear = *(ushort *)(v_nvm_blk_base + 0x4ac);
  if (((((v_nvm_reset_mask_a & 0x100) != 0) || (0x5d0 < v_idle_floor_nv)) ||
      (0x5d0 < v_idle_floor_auto_gear)) && (idle_floor_from_cal(), 0x5d0 < v_idle_floor_nv)) {
    v_idle_floor_auto_gear = 0;
    v_idle_floor_nv = 0;
  }
  DAT_00e77a = 0;
  return;
}


/* ---- disassembly ----
0ddd46  mov r12,0xe76e
0ddd4a  mov r13,0xe770
0ddd4e  add r12,#0x4aa
0ddd52  addc r13,#0x0
0ddd54  exts r13, #0x1
0ddd56  mov r12,[r12]
0ddd58  mov 0xe774,r12
0ddd5c  mov r13,0xe76e
0ddd60  mov r14,0xe770
0ddd64  add r13,#0x4ac
0ddd68  addc r14,#0x0
0ddd6a  exts r14, #0x1
0ddd6c  mov r13,[r13]
0ddd6e  mov 0xe772,r13
0ddd72  mov r14,0xe776
0ddd76  jb r14.0x8,0x0ddd86
0ddd7a  cmp r12,#0x5d0
0ddd7e  jmpr cc_UGT,0x0ddd86
0ddd80  cmp r13,#0x5d0
0ddd84  jmpr cc_ULE,0x0ddd9c
0ddd86  LAB_0ddd86: calls 0x0df97a
0ddd8a  mov r12,0xe774
0ddd8e  cmp r12,#0x5d0
0ddd92  jmpr cc_ULE,0x0ddd9c
0ddd94  mov 0xe772,0xff1c
0ddd98  mov 0xe774,0xff1c
0ddd9c  LAB_0ddd9c: mov 0xe77a,0xff1c
0ddda0  rets
*/
