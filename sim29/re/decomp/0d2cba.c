// cat_temp_crank_start @ 0d2cba  (52 bytes)

/* Crank-start hook (0ddd88): clears cum-air 0xD274 & light-off flags 0xFD72.12..15, loads 0xD278
   (map 93816 vs start ECT 0xE310), seeds 0xD26A from ambient 0xD27C */

void cat_temp_crank_start(void)

{
  short sVar1;
  undefined1 uVar2;
  ushort uVar3;
  undefined2 uVar4;
  
  v_cat_cum_air = 0;
  uVar3 = DAT_00fd72;
  DAT_00fd72 = uVar3 & 0xbfff;
  uVar3 = DAT_00fd72;
  DAT_00fd72 = uVar3 & 0xdfff;
  uVar3 = DAT_00fd72;
  DAT_00fd72 = uVar3 & 0xefff;
  uVar3 = DAT_00fd72;
  DAT_00fd72 = uVar3 & 0x7fff;
  uVar2 = v_ect_at_start;
  uVar4 = lib_map1d_u16_x8(0x7816,uVar2);
  DAT_00d278 = uVar4;
  sVar1 = DAT_00d27c;
  if (sVar1 < 1) {
    uVar4 = 0;
  }
  else {
    uVar4 = DAT_00d27c;
  }
  DAT_00d26a = uVar4;
  return;
}


/* ---- disassembly ----
0d2cba  mov 0xd274,0xff1c
0d2cbe  bclr 0xfd72.0xe
0d2cc0  bclr 0xfd72.0xd
0d2cc2  bclr 0xfd72.0xc
0d2cc4  bclr 0xfd72.0xf
0d2cc6  mov r12,#0x7816
0d2cca  movbz r13,0xe310
0d2cce  calls 0x09808a
0d2cd2  mov 0xd278,r4
0d2cd6  mov r5,0xd27c
0d2cda  cmp r5,#0x0
0d2cdc  jmpr cc_SLE,0x0d2ce6
0d2cde  jmpr cc_UC,0x0d2ce0
0d2ce0  LAB_0d2ce0: mov r4,0xd27c
0d2ce4  jmpr cc_UC,0x0d2ce8
0d2ce6  LAB_0d2ce6: mov r4,#0x0
0d2ce8  LAB_0d2ce8: mov 0xd26a,r4
0d2cec  rets
*/
