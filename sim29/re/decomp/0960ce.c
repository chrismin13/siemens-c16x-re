// mon_coolant_track @ 0960ce  (204 bytes)

/* slot 0 (40 ms, flow 0xE3C4): when 0xFD58.15 tracks 0xE30E (substitute 0xE7C4 if >0xF3F4D=60 C &
   0xE30E<0xF3F4E=19.5 C) rate-limited by 0xF3F4C (13=9.75 C) every 0xF3F49+1 (25 passes=1.0 s) ->
   0xE305 (~0xE307) (S75 0a580a) */

void mon_coolant_track(void)

{
  char cVar1;
  byte bVar2;
  char cVar3;
  ushort uVar4;
  byte bVar5;
  byte bVar6;
  byte bVar7;
  
  cVar1 = v_mon_flow_slot0;
  v_mon_flow_slot0 = cVar1 + '\a';
  bVar5 = v_mon_ect;
  bVar7 = v_mon_ect;
  bVar2 = v_mon_ect_cpl;
  if (bVar7 != (byte)~bVar2) {
    uVar4 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar4 | 0x80;
    uVar4 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar4 & 0xbfff;
  }
  cVar1 = v_mon_ect_timer;
  bVar7 = v_mon_ect_timer;
  bVar2 = v_mon_ect_timer_cpl;
  if (bVar7 != (byte)~bVar2) {
    uVar4 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar4 | 0x80;
    uVar4 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar4 & 0xbfff;
  }
  uVar4 = v_mon_enable_flags;
  if ((uVar4 & 0x8000) == 0) {
    bVar5 = v_ect;
    bVar7 = 0;
  }
  else {
    bVar7 = v_ect;
    bVar2 = v_ect_model_nvm;
    bVar6 = bVar7;
    if ((c_mon_ect_sub_hi < bVar2) && (bVar6 = bVar2, c_mon_ect_sub_lo <= bVar7)) {
      bVar6 = bVar7;
    }
    if (cVar1 == '\0') {
      bVar5 = lib_ratelim_u16(bVar6,bVar5,c_mon_ect_ratelim);
      bVar7 = c_mon_ect_step_div;
    }
    else {
      bVar7 = cVar1 - 1;
    }
  }
  v_mon_ect_timer = bVar7;
  v_mon_ect_timer_cpl = ~bVar7;
  bVar2 = v_mon_ect_timer;
  if (bVar7 != bVar2) {
    uVar4 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar4 | 0x80;
    uVar4 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar4 & 0xbfff;
  }
  v_mon_ect = bVar5;
  v_mon_ect_cpl = ~bVar5;
  bVar7 = v_mon_ect;
  if (bVar5 != bVar7) {
    uVar4 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar4 | 0x80;
    uVar4 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar4 & 0xbfff;
  }
  cVar1 = v_mon_flow_slot0;
  cVar3 = v_mon_flow_slot0;
  v_mon_flow_slot0 = cVar3 + cVar1;
  return;
}


/* ---- disassembly ----
0960ce  mov [-r0],r9
0960d0  mov [-r0],r8
0960d2  mov [-r0],r7
0960d4  mov [-r0],r6
0960d6  movb RL4,#0x7
0960d8  addb 0xe3c4,RL4
0960dc  movb RL4,0xe305
0960e0  mov r9,r4
0960e2  movb RL4,0xe305
0960e6  movb RL5,0xe307
0960ea  cplb RL5
0960ec  cmpb RL4,RL5
0960ee  jmpr cc_EQ,0x0960f4
0960f0  bset 0xfd9a.0x7
0960f2  bclr 0xfdf0.0xe
0960f4  LAB_0960f4: movb RL4,0xe306
0960f8  mov r8,r4
0960fa  movb RL4,0xe306
0960fe  movb RL5,0xe308
096102  cplb RL5
096104  cmpb RL4,RL5
096106  jmpr cc_EQ,0x09610c
096108  bset 0xfd9a.0x7
09610a  bclr 0xfdf0.0xe
09610c  LAB_09610c: jnb 0xfd58.0xf,0x09614c
096110  movb RL7,0xe30e
096114  movb RL6,0xe7c4
096118  cmpb RL6,0x3f4d
09611c  jmpr cc_ULE,0x096126
09611e  cmpb RL7,0x3f4e
096122  jmpr cc_NC,0x096126
096124  movb RL7,RL6
096126  LAB_096126: mov r4,r8
096128  cmpb RL4,#0x0
09612a  jmpr cc_NE,0x096144
09612c  movbz r12,RL7
09612e  mov r4,r9
096130  movbz r13,RL4
096132  movbz r14,0x3f4c
096136  calls 0x098a88
09613a  mov r9,r4
09613c  movb RL4,0x3f49
096140  mov r8,r4
096142  jmpr cc_UC,0x096154
096144  LAB_096144: mov r4,r8
096146  subb RL4,#0x1
096148  mov r8,r4
09614a  jmpr cc_UC,0x096154
09614c  LAB_09614c: movb RL4,0xe30e
096150  mov r9,r4
096152  mov r8,#0x0
096154  LAB_096154: mov r4,r8
096156  movb 0xe306,RL4
09615a  mov r4,r8
09615c  cplb RL4
09615e  movb 0xe308,RL4
096162  mov r5,r8
096164  cmpb RL5,0xe306
096168  jmpr cc_EQ,0x09616e
09616a  bset 0xfd9a.0x7
09616c  bclr 0xfdf0.0xe
09616e  LAB_09616e: mov r4,r9
096170  movb 0xe305,RL4
096174  mov r4,r9
096176  cplb RL4
096178  movb 0xe307,RL4
09617c  mov r5,r9
09617e  cmpb RL5,0xe305
096182  jmpr cc_EQ,0x096188
096184  bset 0xfd9a.0x7
096186  bclr 0xfdf0.0xe
096188  LAB_096188: movb RL4,0xe3c4
09618c  addb 0xe3c4,RL4
096190  mov r6,[r0+]
096192  mov r7,[r0+]
096194  mov r8,[r0+]
096196  mov r9,[r0+]
096198  rets
*/
