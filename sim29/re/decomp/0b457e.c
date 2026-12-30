// ign_opt_sum @ 0b457e  (48 bytes)

/* 10 ms (0b30dc): 0xE174 = clamp_u8(0xE163 [opt] + s8(0xE176) [temp] + s8(0xE16F) [VCT]) (homolog
   S75 0ba124) */

void ign_opt_sum(void)

{
  short sVar1;
  byte bVar2;
  char cVar3;
  char cVar4;
  undefined1 uVar5;
  
  bVar2 = v_ign_opt_map_out;
  cVar4 = v_ign_temp_corr_opt;
  cVar3 = v_ign_vct_ofs_opt;
  sVar1 = (ushort)bVar2 + (short)cVar4 + (short)cVar3;
  if (sVar1 < 0x100) {
    if (sVar1 < 0) {
      uVar5 = 0;
    }
    else {
      uVar5 = (undefined1)sVar1;
    }
  }
  else {
    uVar5 = 0xff;
  }
  v_ign_opt_sum = uVar5;
  return;
}


/* ---- disassembly ----
0b457e  movbz r12,0xe163
0b4582  movbs r4,0xe176
0b4586  add r12,r4
0b4588  movbs r4,0xe16f
0b458c  add r12,r4
0b458e  cmp r12,#0xff
0b4592  jmpr cc_SLE,0x0b459c
0b4594  jmpr cc_UC,0x0b4596
0b4596  LAB_0b4596: mov r4,#0xff
0b459a  jmpr cc_UC,0x0b45a8
0b459c  LAB_0b459c: cmp r12,#0x0
0b459e  jmpr cc_SGE,0x0b45a6
0b45a0  jmpr cc_UC,0x0b45a2
0b45a2  LAB_0b45a2: mov r4,#0x0
0b45a4  jmpr cc_UC,0x0b45a8
0b45a6  LAB_0b45a6: mov r4,r12
0b45a8  LAB_0b45a8: movb 0xe174,RL4
0b45ac  rets
*/
