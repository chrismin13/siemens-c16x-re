// sens_ect_adc_read @ 0d373e  (104 bytes)

/* 1 s (slot 0 of 0d394c) ECT NTC linearization: reads ADC 0xF916 -> 0xD282, 32-pt u16 map 93896
   (0xFD746: 141.7 to -39.4 C) -> 0xD280/0xE30E; substitutes 0xE7C4/0xD28E on fault 0xE303 */

void sens_ect_adc_read(void)

{
  char cVar1;
  undefined1 uVar2;
  ushort uVar3;
  undefined2 uVar4;
  
  uVar3 = DAT_00f916;
  DAT_00d282 = uVar3 & 0x3ff;
  uVar4 = lib_map1d_u16_x16(0x7896,uVar3 & 0x3ff);
  DAT_00e30f = (char)((ushort)uVar4 >> 8);
  uVar3 = DAT_00fd72;
  if (((uVar3 & 0x100) == 0) && (uVar3 = DAT_00fd72, (uVar3 & 0x200) == 0)) {
    cVar1 = v_ect_diag_st;
    if ((cVar1 == '\0') && (cVar1 = v_ect_plaus_st, cVar1 == '\0')) {
      uVar2 = DAT_00e30f;
      v_ect = uVar2;
      DAT_00d280 = uVar4;
    }
  }
  else {
    uVar2 = v_ect_model_nvm;
    v_ect = uVar2;
    uVar4 = DAT_00d28e;
    DAT_00d280 = uVar4;
  }
  uVar3 = v_eng_state_flags;
  if ((uVar3 & 0x100) != 0) {
    uVar2 = v_ect;
    v_ect_at_start = uVar2;
  }
  return;
}


/* ---- disassembly ----
0d373e  mov [-r0],r9
0d3740  mov r4,0xf916
0d3744  and r4,#0x3ff
0d3748  mov 0xd282,r4
0d374c  mov r12,#0x7896
0d3750  mov r13,r4
0d3752  calls 0x097dbc
0d3756  mov r9,r4
0d3758  mov r4,r9
0d375a  shr r4,#0x8
0d375c  movb 0xe30f,RL4
0d3760  jb 0xfd72.0x8,0x0d3768
0d3764  jnb 0xfd72.0x9,0x0d377a
0d3768  LAB_0d3768: movb RL4,0xe7c4
0d376c  movb 0xe30e,RL4
0d3770  mov r4,0xd28e
0d3774  mov 0xd280,r4
0d3778  jmpr cc_UC,0x0d3796
0d377a  LAB_0d377a: movb RL4,0xe303
0d377e  cmpb RL4,#0x0
0d3780  jmpr cc_NE,0x0d3796
0d3782  movb RL5,0xe304
0d3786  cmpb RL5,#0x0
0d3788  jmpr cc_NE,0x0d3796
0d378a  movb RL3,0xe30f
0d378e  movb 0xe30e,RL3
0d3792  mov 0xd280,r9
0d3796  LAB_0d3796: jnb 0xfd30.0x8,0x0d37a2
0d379a  movb RL4,0xe30e
0d379e  movb 0xe310,RL4
0d37a2  LAB_0d37a2: mov r9,[r0+]
0d37a4  rets
*/
