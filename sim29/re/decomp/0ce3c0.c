// lam_trim_diag_peak_1s @ 0ce3c0  (24 bytes)

/* Task 0x42 (1 s Q3): latches peak modelled oil temperature 0xE2D4 into 0xC87F while engine running
    */

void lam_trim_diag_peak_1s(void)

{
  byte bVar1;
  byte bVar2;
  undefined1 uVar3;
  ushort uVar4;
  
  uVar4 = v_eng_state_flags;
  if ((uVar4 & 0x100) == 0) {
    bVar1 = DAT_00c87f;
    bVar2 = DAT_00e2d4;
    if (bVar1 < bVar2) {
      uVar3 = DAT_00e2d4;
      DAT_00c87f = uVar3;
    }
  }
  return;
}


/* ---- disassembly ----
0ce3c0  jb 0xfd30.0x8,0x0ce3d6
0ce3c4  movb RL4,0xc87f
0ce3c8  cmpb RL4,0xe2d4
0ce3cc  jmpr cc_NC,0x0ce3d6
0ce3ce  movb RL5,0xe2d4
0ce3d2  movb 0xc87f,RL5
0ce3d6  LAB_0ce3d6: rets
*/
