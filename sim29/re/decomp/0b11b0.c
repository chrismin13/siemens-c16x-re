// obd_ff_prep_runtime @ 0b11b0  (40 bytes)

/* Prepares runtime/odometer snapshot word 0xCB06 = (0xC2B8:BA / 48) and flag 0xE142 = 0xFD1E.4,
   calls 09f286 before freeze-frame copy (called by 0b08d2/0b0b2e) */

void obd_ff_prep_runtime(undefined2 param_1)

{
  undefined2 uVar1;
  ushort uVar2;
  undefined2 uVar3;
  
  uVar2 = v_eng_thst_flags;
  DAT_00e142 = (char)((uVar2 & 0x10) >> 4);
  uVar3 = v_odo_total_lo;
  uVar1 = v_odo_total_hi;
  uVar3 = lib_div_u32_u16_rnd_sat(uVar3,uVar1,0x30,param_1);
  DAT_00cb06 = uVar3;
  diag_hist_on_new_dtc();
  return;
}


/* ---- disassembly ----
0b11b0  mov [-r0],r12
0b11b2  movb RL4,#0x0
0b11b4  bmov r4.0x0,0xfd1e.0x4
0b11b8  movb 0xe142,RL4
0b11bc  mov r12,0xc2b8
0b11c0  mov r13,0xc2ba
0b11c4  mov r14,#0x30
0b11c8  calls 0x09888e
0b11cc  mov 0xcb06,r4
0b11d0  calls 0x09f286
0b11d4  add r0,#0x2
0b11d6  rets
*/
