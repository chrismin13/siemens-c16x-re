// eng_time_seg_cnt @ 09feee  (42 bytes)

/* Segment Q1 (task 0x0B 0d2776): increments synced segment counter 0xC92C (while 0xFDD4.8) and
   fueled-crank segment counter 0xE065 (while 0xFD3E.7 & 0xFD30.9) */

void eng_time_seg_cnt(void)

{
  ushort uVar1;
  undefined1 uVar2;
  undefined2 uVar3;
  
  uVar1 = v_crk_sync_flags;
  if ((uVar1 & 0x100) != 0) {
    uVar3 = v_eng_sync_seg_cnt;
    uVar3 = lib_add_sat_u16(uVar3,1);
    v_eng_sync_seg_cnt = uVar3;
  }
  uVar1 = v_inj_cut_flags;
  if (((uVar1 & 0x80) != 0) && (uVar1 = v_eng_state_flags, (uVar1 & 0x200) != 0)) {
    uVar2 = v_eng_crk_inj_segs;
    uVar2 = lib_add_sat_u8(uVar2,1);
    v_eng_crk_inj_segs = uVar2;
  }
  return;
}


/* ---- disassembly ----
09feee  jnb 0xfdd4.0x8,0x09ff00
09fef2  mov r12,0xc92c
09fef6  mov r13,#0x1
09fef8  calls 0x09854e
09fefc  mov 0xc92c,r4
09ff00  LAB_09ff00: jnb 0xfd3e.0x7,0x09ff16
09ff04  jnb 0xfd30.0x9,0x09ff16
09ff08  movbz r12,0xe065
09ff0c  mov r13,#0x1
09ff0e  calls 0x09853e
09ff12  movb 0xe065,RL4
09ff16  LAB_09ff16: rets
*/
