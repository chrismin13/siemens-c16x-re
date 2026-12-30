// diag_hist_on_dtc_clear @ 09f256  (48 bytes)

/* Called by obd_mode04_post_clear (0c0004): syncs 0xC204=v_dtc_cnt (0xC3D0), advances history slot
   SM 09fac2 with clear flag 0xFD1C.5, increments DTC-clear counter 0xC203 */

undefined1 diag_hist_on_dtc_clear(undefined2 param_1)

{
  char cVar1;
  undefined1 uVar2;
  ushort uVar3;
  undefined1 uVar4;
  
  uVar4 = 2;
  uVar2 = v_obd_dtc_slot_cnt;
  v_nvm_hist_dtc_last = uVar2;
  if ((char)param_1 == '\x01') {
    uVar3 = v_baro_hist_flags;
    v_baro_hist_flags = uVar3 | 0x20;
    diag_hist_slot_sm(param_1);
    cVar1 = v_nvm_hist_clr_cnt;
    v_nvm_hist_clr_cnt = cVar1 + '\x01';
    uVar3 = v_baro_hist_flags;
    if ((uVar3 & 0x20) == 0) {
      uVar4 = 1;
    }
    else {
      uVar3 = v_baro_hist_flags;
      v_baro_hist_flags = uVar3 & 0xffdf;
    }
  }
  return uVar4;
}


/* ---- disassembly ----
09f256  mov [-r0],r12
09f258  mov [-r0],r6
09f25a  movb RL6,#0x2
09f25c  movb RL4,0xc3d0
09f260  movb 0xc204,RL4
09f264  mov r5,r12
09f266  cmpb RL5,#0x1
09f268  jmpr cc_NE,0x09f27e
09f26a  bset 0xfd1c.0x5
09f26c  calls 0x09fac2
09f270  subb 0xc203,0xff1e
09f274  jnb 0xfd1c.0x5,0x09f27c
09f278  bclr 0xfd1c.0x5
09f27a  jmpr cc_UC,0x09f27e
09f27c  LAB_09f27c: movb RL6,#0x1
09f27e  LAB_09f27e: movb RL4,RL6
09f280  mov r6,[r0+]
09f282  add r0,#0x2
09f284  rets
*/
