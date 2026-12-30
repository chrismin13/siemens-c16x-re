// sens_ect_crank_start @ 0d3680  (162 bytes)

/* Crank-start hook (0ddd88): latches start ECT 0xE310 & start IAT 0xE313, maps initial ECT model
   warmup offset (938be) and seeds model state 0xE314 */

void sens_ect_crank_start(void)

{
  undefined2 uVar1;
  char cVar2;
  byte bVar3;
  ushort uVar4;
  undefined1 uVar5;
  undefined1 uVar6;
  
  DAT_00d290 = 0;
  cVar2 = v_ect_diag_st;
  if ((cVar2 != '\0') && (uVar4 = DAT_00fd74, (uVar4 & 0x20) != 0)) {
    cVar2 = v_iat_diag_st;
    if (cVar2 == '\0') {
      bVar3 = v_iat;
      v_ect = bVar3;
      DAT_00d280 = (ushort)bVar3 << 8;
    }
    else {
      v_ect = DAT_0f1f6b;
      DAT_00d280 = (ushort)DAT_0f1f6b << 8;
    }
  }
  uVar6 = v_ect;
  v_ect_at_start = uVar6;
  uVar6 = v_iat;
  v_iat_at_start = uVar6;
  uVar4 = DAT_00fd74;
  if ((uVar4 & 0x20) == 0) {
    uVar4 = DAT_00fd74;
    DAT_00fd74 = uVar4 | 0x20;
  }
  else {
    uVar6 = v_ect_model_nvm;
    uVar5 = lib_map1d_u8_x8(0x78be,uVar6);
    uVar6 = v_ect_at_start;
    uVar6 = lib_sub_sat_u8(uVar6,uVar5);
    sys_pair8_write(0xe7c4,0xe7c5,uVar6);
    bVar3 = v_ect_model_nvm;
    DAT_00d28a = 0;
    DAT_00d28c = (ushort)bVar3 << 8;
    uVar1 = DAT_00d28c;
    DAT_00d28e = uVar1;
  }
  v_ect_model_state = 1;
  return;
}


/* ---- disassembly ----
0d3680  mov [-r0],r6
0d3682  mov 0xd290,0xff1c
0d3686  movb RL4,0xe303
0d368a  cmpb RL4,#0x0
0d368c  jmpr cc_EQ,0x0d36bc
0d368e  jnb 0xfd74.0x5,0x0d36bc
0d3692  movb RL5,0xe321
0d3696  cmpb RL5,#0x0
0d3698  jmpr cc_NE,0x0d36ac
0d369a  movb RL3,0xe311
0d369e  movb 0xe30e,RL3
0d36a2  movbz r4,RL3
0d36a4  shl r4,#0x8
0d36a6  mov 0xd280,r4
0d36aa  jmpr cc_UC,0x0d36bc
0d36ac  LAB_0d36ac: movb RL4,0x1f6b
0d36b0  movb 0xe30e,RL4
0d36b4  movbz r4,RL4
0d36b6  shl r4,#0x8
0d36b8  mov 0xd280,r4
0d36bc  LAB_0d36bc: movb RL4,0xe30e
0d36c0  movb 0xe310,RL4
0d36c4  movb RL5,0xe311
0d36c8  movb 0xe313,RL5
0d36cc  jnb 0xfd74.0x5,0x0d3716
0d36d0  mov r12,#0x78be
0d36d4  movbz r13,0xe7c4
0d36d8  calls 0x0979ca
0d36dc  movb RL6,RL4
0d36de  movbz r12,0xe310
0d36e2  movbz r13,RL6
0d36e4  calls 0x099064
0d36e8  movbz r14,RL4
0d36ea  mov r12,#0xe7c4
0d36ee  mov r13,#0xe7c5
0d36f2  calls 0x09aac4
0d36f6  movbz r4,0xe7c4
0d36fa  mov r5,#0x0
0d36fc  mov r5,r4
0d36fe  shl r5,#0x8
0d3700  mov r4,0xff1c
0d3704  mov 0xd28a,r4
0d3708  mov 0xd28c,r5
0d370c  mov r2,0xd28c
0d3710  mov 0xd28e,r2
0d3714  jmpr cc_UC,0x0d3718
0d3716  LAB_0d3716: bset 0xfd74.0x5
0d3718  LAB_0d3718: movb RL4,#0x1
0d371a  movb 0xe314,RL4
0d371e  mov r6,[r0+]
0d3720  rets
*/
