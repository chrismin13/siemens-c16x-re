// diag_3b_did26_vmax @ 0b84a6  (44 bytes)

/* Tester write $3B 26, top speed limit: accepts cal 0x70443 = 170 km/h and more, puts it in C8B7
   with FD48.8 and applies it through 0b852e. FF goes back to the calibration value (0x70441 = 240).
   Lower values get NRC 31. The only item that needs security (table 0x9151E). It goes into the
   adaptation memory (+0x114) with the next save, but does not ask for one itself */

void diag_3b_did26_vmax(void)

{
  byte bVar1;
  
  bVar1 = *(byte *)((uint3)(v_diag_req_ptr & 0x3fff) + 0x70000);
  if (bVar1 < c_vmax_min) {
    v_diag_nrc = 0x31;
    return;
  }
  if (bVar1 == 0xff) {
    DAT_00fd48 = DAT_00fd48 & 0xfeff;
  }
  else {
    DAT_00fd48 = DAT_00fd48 | 0x100;
  }
  v_vmax_nvm = bVar1;
  drv_vmax_select();
  return;
}


/* ---- disassembly ----
0b84a6  mov r12,0xf422
0b84aa  movb RL1,[r12]
0b84ac  cmpb RL1,0x443
0b84b0  jmpr cc_C,0x0b84c8
0b84b2  movb 0xc8b7,RL1
0b84b6  cmpb RL1,#0xff
0b84ba  jmpr cc_EQ,0x0b84c0
0b84bc  bset 0xfd48.0x8
0b84be  jmpr cc_UC,0x0b84c2
0b84c0  LAB_0b84c0: bclr 0xfd48.0x8
0b84c2  LAB_0b84c2: calls 0x0b852e
0b84c6  rets
0b84c8  LAB_0b84c8: movb RL1,#0x31
0b84cc  movb 0xf435,RL1
0b84d0  rets
*/
