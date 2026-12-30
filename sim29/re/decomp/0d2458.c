// io_starter_crank_sm @ 0d2458  (306 bytes)

/* 10 ms (called by 0d25b8) starter crank-inhibitor state machine (0xE2FF: 0=READY, 1=CRANKING,
   2=RUNNING, 3=LOCKOUT): cuts starter enable 0xFD70.10 once RPM > 0xD256 for 0xD258 passes or on 30
   s timeout / Vbat > 0xF215B */

void io_starter_crank_sm(void)

{
  ushort uVar1;
  short sVar2;
  ushort uVar3;
  ushort uVar4;
  char cVar5;
  undefined1 uVar6;
  byte bVar7;
  undefined2 uVar8;
  
  cVar5 = v_starter_state;
  if (cVar5 == '\0') {
    uVar1 = DAT_00fd70;
    if ((uVar1 & 0x4000) != 0) {
      v_starter_state = 1;
      uVar1 = DAT_00fd70;
      DAT_00fd70 = uVar1 & 0xbfff;
      cVar5 = DAT_00e300;
      DAT_00e301 = cVar5;
      if (cVar5 == '\0') {
        uVar1 = DAT_00fd70;
        DAT_00fd70 = uVar1 | 0x1000;
      }
      else {
        uVar1 = DAT_00fd72;
        DAT_00fd72 = uVar1 | 1;
      }
    }
  }
  else if (cVar5 == '\x01') {
    uVar1 = DAT_00fd70;
    if (((uVar1 & 0x2000) == 0) || (sVar2 = DAT_00d254, sVar2 != 0)) {
      bVar7 = v_ubatt;
      if ((DAT_0f215b < bVar7) || (uVar1 = DAT_00fdaa, (uVar1 & 0x1000) == 0)) {
        v_starter_state = 2;
        uVar1 = DAT_00fd72;
        DAT_00fd72 = uVar1 & 0xfffe;
      }
    }
    else {
      uVar1 = DAT_00fd70;
      DAT_00fd70 = uVar1 | 0x800;
      v_starter_state = 2;
      uVar1 = DAT_00fd72;
      DAT_00fd72 = uVar1 & 0xfffe;
    }
    uVar1 = DAT_00fd70;
    if (((uVar1 & 0x1000) != 0) || (uVar1 = DAT_00fd70, (uVar1 & 0x8000) != 0)) {
      v_starter_state = 3;
      uVar1 = DAT_00fd70;
      DAT_00fd70 = uVar1 & 0x7fff;
      uVar1 = DAT_00fd72;
      DAT_00fd72 = uVar1 & 0xfffe;
    }
  }
  else if (cVar5 == '\x02') {
    uVar1 = v_eng_state_flags;
    if ((uVar1 & 0x100) != 0) {
      v_starter_state = 0;
      uVar1 = DAT_00fd70;
      DAT_00fd70 = uVar1 & 0xefff;
      uVar1 = DAT_00fd70;
      DAT_00fd70 = uVar1 & 0x7fff;
      uVar1 = DAT_00fd70;
      DAT_00fd70 = uVar1 & 0xf7ff;
    }
  }
  else if (cVar5 == '\x03') {
    uVar1 = DAT_00fdaa;
    if ((((uVar1 & 0x1000) == 0) || (DAT_0f2298 != '\0')) &&
       (uVar1 = v_eng_state_flags, (uVar1 & 0x100) != 0)) {
      v_starter_state = 0;
      uVar1 = DAT_00fd70;
      DAT_00fd70 = uVar1 & 0xefff;
      uVar1 = DAT_00fd70;
      DAT_00fd70 = uVar1 & 0x7fff;
    }
  }
  else {
    v_starter_state = 0;
  }
  cVar5 = v_starter_state;
  if (cVar5 == '\0') {
    uVar1 = DAT_00fd70;
    DAT_00fd70 = uVar1 | 0x400;
    uVar1 = DAT_00fdaa;
    if ((uVar1 & 0x2000) != 0) {
      uVar8 = v_starter_hold_cnt;
      DAT_00d254 = uVar8;
      uVar6 = DAT_00e300;
      DAT_00e301 = uVar6;
      uVar1 = DAT_00fd70;
      DAT_00fd70 = uVar1 & 0xf7ff;
      return;
    }
    DAT_00d254 = 0;
    DAT_00e301 = 0;
    return;
  }
  if (cVar5 != '\x01') {
    if (cVar5 == '\x02') {
      uVar1 = DAT_00fd70;
      DAT_00fd70 = uVar1 & 0xfbff;
      DAT_00d254 = 0;
      DAT_00e301 = 0;
      return;
    }
    if (cVar5 != '\x03') {
      v_starter_state = 0;
      return;
    }
    DAT_00d254 = 0;
    DAT_00e301 = 0;
    uVar1 = DAT_00fd70;
    DAT_00fd70 = uVar1 & 0xfbff;
    return;
  }
  uVar1 = v_rpm_u16;
  uVar3 = v_starter_exit_rpm;
  uVar4 = v_starter_exit_rpm;
  if (uVar1 == uVar4 || uVar1 < uVar3) {
    uVar1 = DAT_00fd70;
    DAT_00fd70 = uVar1 & 0xdfff;
    return;
  }
  uVar1 = DAT_00fd70;
  if ((uVar1 & 0x2000) == 0) {
    uVar8 = v_starter_hold_cnt;
    uVar8 = lib_sub_sat_u16(uVar8,1);
    DAT_00d254 = uVar8;
    uVar1 = DAT_00fd70;
    DAT_00fd70 = uVar1 | 0x2000;
    return;
  }
  uVar8 = DAT_00d254;
  uVar8 = lib_sub_sat_u16(uVar8,1);
  DAT_00d254 = uVar8;
  return;
}


/* ---- disassembly ----
0d2458  movb RL4,0xe2ff
0d245c  cmpb RL4,#0x0
0d245e  jmpr cc_EQ,0x0d246e
0d2460  cmpb RL4,#0x1
0d2462  jmpr cc_EQ,0x0d248e
0d2464  cmpb RL4,#0x2
0d2466  jmpr cc_EQ,0x0d24d0
0d2468  cmpb RL4,#0x3
0d246a  jmpr cc_EQ,0x0d24e0
0d246c  jmpr cc_UC,0x0d24fa
0d246e  LAB_0d246e: jnb 0xfd70.0xe,0x0d24fe
0d2472  movb RL4,#0x1
0d2474  movb 0xe2ff,RL4
0d2478  bclr 0xfd70.0xe
0d247a  movb RL5,0xe300
0d247e  movb 0xe301,RL5
0d2482  cmpb RL5,#0x0
0d2484  jmpr cc_EQ,0x0d248a
0d2486  bset 0xfd72.0x0
0d2488  jmpr cc_UC,0x0d24fe
0d248a  LAB_0d248a: bset 0xfd70.0xc
0d248c  jmpr cc_UC,0x0d24fe
0d248e  LAB_0d248e: jnb 0xfd70.0xd,0x0d24a6
0d2492  mov r4,0xd254
0d2496  cmp r4,#0x0
0d2498  jmpr cc_NE,0x0d24a6
0d249a  bset 0xfd70.0xb
0d249c  movb RL4,#0x2
0d249e  movb 0xe2ff,RL4
0d24a2  bclr 0xfd72.0x0
0d24a4  jmpr cc_UC,0x0d24bc
0d24a6  LAB_0d24a6: movb RL4,0xe382
0d24aa  cmpb RL4,0x215b
0d24ae  jmpr cc_UGT,0x0d24b4
0d24b0  jb 0xfdaa.0xc,0x0d24bc
0d24b4  LAB_0d24b4: movb RL4,#0x2
0d24b6  movb 0xe2ff,RL4
0d24ba  bclr 0xfd72.0x0
0d24bc  LAB_0d24bc: jb 0xfd70.0xc,0x0d24c4
0d24c0  jnb 0xfd70.0xf,0x0d24fe
0d24c4  LAB_0d24c4: movb RL4,#0x3
0d24c6  movb 0xe2ff,RL4
0d24ca  bclr 0xfd70.0xf
0d24cc  bclr 0xfd72.0x0
0d24ce  jmpr cc_UC,0x0d24fe
0d24d0  LAB_0d24d0: jnb 0xfd30.0x8,0x0d24fe
0d24d4  movb 0xe2ff,0xff1c
0d24d8  bclr 0xfd70.0xc
0d24da  bclr 0xfd70.0xf
0d24dc  bclr 0xfd70.0xb
0d24de  jmpr cc_UC,0x0d24fe
0d24e0  LAB_0d24e0: jnb 0xfdaa.0xc,0x0d24ec
0d24e4  movb RL4,0x2298
0d24e8  cmpb RL4,#0x0
0d24ea  jmpr cc_EQ,0x0d24fe
0d24ec  LAB_0d24ec: jnb 0xfd30.0x8,0x0d24fe
0d24f0  movb 0xe2ff,0xff1c
0d24f4  bclr 0xfd70.0xc
0d24f6  bclr 0xfd70.0xf
0d24f8  jmpr cc_UC,0x0d24fe
0d24fa  LAB_0d24fa: movb 0xe2ff,0xff1c
0d24fe  LAB_0d24fe: movb RL4,0xe2ff
0d2502  cmpb RL4,#0x0
0d2504  jmpr cc_EQ,0x0d2514
0d2506  cmpb RL4,#0x1
0d2508  jmpr cc_EQ,0x0d2538
0d250a  cmpb RL4,#0x2
0d250c  jmpr cc_EQ,0x0d256c
0d250e  cmpb RL4,#0x3
0d2510  jmpr cc_EQ,0x0d2578
0d2512  jmpr cc_UC,0x0d2584
0d2514  LAB_0d2514: bset 0xfd70.0xa
0d2516  jnb 0xfdaa.0xd,0x0d252e
0d251a  mov r4,0xd258
0d251e  mov 0xd254,r4
0d2522  movb RL4,0xe300
0d2526  movb 0xe301,RL4
0d252a  bclr 0xfd70.0xb
0d252c  rets
0d252e  LAB_0d252e: mov 0xd254,0xff1c
0d2532  movb 0xe301,0xff1c
0d2536  rets
0d2538  LAB_0d2538: mov r4,0xd198
0d253c  cmp r4,0xd256
0d2540  jmpr cc_ULE,0x0d2568
0d2542  jb 0xfd70.0xd,0x0d2558
0d2546  mov r12,0xd258
0d254a  mov r13,#0x1
0d254c  calls 0x09909e
0d2550  mov 0xd254,r4
0d2554  bset 0xfd70.0xd
0d2556  rets
0d2558  LAB_0d2558: mov r12,0xd254
0d255c  mov r13,#0x1
0d255e  calls 0x09909e
0d2562  mov 0xd254,r4
0d2566  rets
0d2568  LAB_0d2568: bclr 0xfd70.0xd
0d256a  rets
0d256c  LAB_0d256c: bclr 0xfd70.0xa
0d256e  mov 0xd254,0xff1c
0d2572  movb 0xe301,0xff1c
0d2576  rets
0d2578  LAB_0d2578: mov 0xd254,0xff1c
0d257c  movb 0xe301,0xff1c
0d2580  bclr 0xfd70.0xa
0d2582  rets
0d2584  LAB_0d2584: movb 0xe2ff,0xff1c
0d2588  rets
*/
