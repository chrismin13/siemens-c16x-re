// sens_ect_wakeup_init @ 0d35f4  (140 bytes)

/* KL15-on init (0ddb62): re-runs ECT/IAT circuit diags (0d2b24, 0d4a14) and updates ECT
   0xE30E/0xD280 from ADC 0xF916 (map 93896) or modelled fallback */

void sens_ect_wakeup_init(void)

{
  char cVar1;
  byte bVar2;
  undefined1 uVar3;
  ushort uVar4;
  undefined2 uVar5;
  
  sens_ect_circuit_diag();
  sens_iat_circuit_diag();
  cVar1 = v_ect_diag_st;
  if (cVar1 == '\0') {
    uVar4 = DAT_00f916;
    DAT_00d282 = uVar4 & 0x3ff;
    uVar5 = lib_map1d_u16_x16(0x7896,uVar4 & 0x3ff);
    DAT_00d280 = uVar5;
    v_ect = (char)((ushort)uVar5 >> 8);
  }
  else {
    cVar1 = v_iat_diag_st;
    if (cVar1 == '\0') {
      bVar2 = v_iat;
      v_ect = bVar2;
      DAT_00d280 = (ushort)bVar2 << 8;
    }
    else {
      v_ect = DAT_0f1f6b;
      DAT_00d280 = (ushort)DAT_0f1f6b << 8;
    }
  }
  bVar2 = v_ect;
  DAT_00d28a = 0;
  DAT_00d28c = (ushort)bVar2 << 8;
  uVar3 = v_ect;
  sys_pair8_write(0xe7c4,0xe7c5,uVar3);
  uVar5 = DAT_00d280;
  DAT_00d28e = uVar5;
  return;
}


/* ---- disassembly ----
0d35f4  calls 0x0d2b24
0d35f8  calls 0x0d4a14
0d35fc  movb RL4,0xe303
0d3600  cmpb RL4,#0x0
0d3602  jmpr cc_EQ,0x0d3630
0d3604  movb RL5,0xe321
0d3608  cmpb RL5,#0x0
0d360a  jmpr cc_EQ,0x0d361e
0d360c  movb RL3,0x1f6b
0d3610  movb 0xe30e,RL3
0d3614  movbz r4,RL3
0d3616  shl r4,#0x8
0d3618  mov 0xd280,r4
0d361c  jmpr cc_UC,0x0d3650
0d361e  LAB_0d361e: movb RL4,0xe311
0d3622  movb 0xe30e,RL4
0d3626  movbz r4,RL4
0d3628  shl r4,#0x8
0d362a  mov 0xd280,r4
0d362e  jmpr cc_UC,0x0d3650
0d3630  LAB_0d3630: mov r4,0xf916
0d3634  and r4,#0x3ff
0d3638  mov 0xd282,r4
0d363c  mov r12,#0x7896
0d3640  mov r13,r4
0d3642  calls 0x097dbc
0d3646  mov 0xd280,r4
0d364a  shr r4,#0x8
0d364c  movb 0xe30e,RL4
0d3650  LAB_0d3650: movbz r4,0xe30e
0d3654  mov r5,#0x0
0d3656  mov r5,r4
0d3658  shl r5,#0x8
0d365a  mov r4,0xff1c
0d365e  mov 0xd28a,r4
0d3662  mov 0xd28c,r5
0d3666  mov r12,#0xe7c4
0d366a  mov r13,#0xe7c5
0d366e  movbz r14,0xe30e
0d3672  calls 0x09aac4
0d3676  mov r4,0xd280
0d367a  mov 0xd28e,r4
0d367e  rets
*/
