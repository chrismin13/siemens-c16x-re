// ign_adv_sum @ 0b404a  (48 bytes)

/* 10 ms (0b30dc): 0xE171 = clamp_u8(0xE15C [base] + s8(0xE175) [temp] + s8(0xE16E) [VCT]) (homolog
   S75 0b9be0) */

void ign_adv_sum(void)

{
  short sVar1;
  byte bVar2;
  char cVar3;
  char cVar4;
  undefined1 uVar5;
  
  bVar2 = v_ign_base_map_out;
  cVar4 = v_ign_temp_corr_base;
  cVar3 = v_ign_vct_ofs_base;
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
  v_ign_base_sum = uVar5;
  return;
}


/* ---- disassembly ----
0b404a  movbz r12,0xe15c
0b404e  movbs r4,0xe175
0b4052  add r12,r4
0b4054  movbs r4,0xe16e
0b4058  add r12,r4
0b405a  cmp r12,#0xff
0b405e  jmpr cc_SLE,0x0b4068
0b4060  jmpr cc_UC,0x0b4062
0b4062  LAB_0b4062: mov r4,#0xff
0b4066  jmpr cc_UC,0x0b4074
0b4068  LAB_0b4068: cmp r12,#0x0
0b406a  jmpr cc_SGE,0x0b4072
0b406c  jmpr cc_UC,0x0b406e
0b406e  LAB_0b406e: mov r4,#0x0
0b4070  jmpr cc_UC,0x0b4074
0b4072  LAB_0b4072: mov r4,r12
0b4074  LAB_0b4074: movb 0xe171,RL4
0b4078  rets
*/
