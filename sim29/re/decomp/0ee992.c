// sys_isr_cc26_1ms @ 0ee992  (618 bytes)

/* vec 0x3A CC26IC (bank 0xFC2C): 1.000 ms OS tick (CC26+=375 on T8 @ 2.667 us); MAF curve seg sum,
   ADC filters, TRAPs 7E/6D/6B/6E, O2 pull tests, event 12 */

void sys_isr_cc26_1ms(void)

{
  ushort *puVar1;
  ushort uVar2;
  short sVar3;
  char cVar4;
  ushort uVar5;
  ushort uVar6;
  short sVar7;
  undefined2 uVar8;
  undefined1 uVar9;
  
  uVar2 = DAT_00fd96;
  if ((uVar2 & 8) == 0) {
    sVar3 = CC26;
    CC26 = sVar3 + 0x177;
    uVar2 = DAT_00fd96;
    DAT_00fd96 = uVar2 | 8;
  }
  else {
    sVar3 = CC26;
    CC26 = sVar3 + 0x177;
    uVar2 = DAT_00fd96;
    DAT_00fd96 = uVar2 & 0xfff7;
  }
  sVar3 = v_sys_tick_1ms;
  v_sys_tick_1ms = sVar3 + 1;
  uVar2 = DAT_00fd96;
  if ((uVar2 & 0x800) != 0) {
    uVar2 = T1IC;
    T1IC = uVar2 | 0x40;
    uVar2 = T01CON;
    T01CON = uVar2 & 0xb0ff | 0x4300;
    uVar8 = T01CON;
    T01CON = uVar8;
    uVar2 = CC2IC;
    CC2IC = uVar2 | 0x40;
    uVar2 = T78CON;
    T78CON = uVar2 & 0xb0ff | 0x4300;
    uVar8 = T78CON;
    T78CON = uVar8;
    uVar2 = DAT_00d4fc;
    DAT_00e7d4 = (char)((uVar2 & 0x3ff) >> 2);
    uVar9 = DAT_00feaf;
    DAT_00e7d3 = uVar9;
    sVar3 = DAT_00e7e4;
    if (sVar3 != -1) {
      sVar3 = DAT_00e7e4;
      DAT_00e7e4 = sVar3 + 1;
    }
  }
  sVar3 = v_sys_tick_1ms_b;
  v_sys_tick_1ms_b = sVar3 + 1;
  uVar2 = DAT_00d4e6;
  uVar2 = (uVar2 & 0x3ff) >> 2;
  uVar8 = DPP0;
  *(undefined2 *)(uVar2 - 2) = uVar8;
  DPP0 = 0x3c;
  uVar8 = DPP2;
  *(undefined2 *)(uVar2 - 4) = uVar8;
  DPP2 = 0x3f;
  sVar3 = v_maf_curve_ptr;
  puVar1 = (ushort *)((uVar2 - 4) * 2 + sVar3);
  uVar2 = *puVar1;
  uVar5 = DAT_00f766;
  uVar6 = DAT_00f766;
  if (uVar2 != uVar6 && uVar5 <= uVar2) {
    DAT_00f766 = uVar2;
  }
  uVar5 = DAT_00f768;
  if (uVar2 < uVar5) {
    DAT_00f768 = uVar2;
  }
  uVar5 = DAT_00fd92;
  if ((uVar5 & 0x800) == 0) {
    __atomic(3);
    uVar5 = v_maf_seg_sum_a;
    v_maf_seg_sum_a = uVar5 + uVar2;
    sVar3 = DAT_00f76e;
    DAT_00f76e = sVar3 + (ushort)CARRY2(uVar5,uVar2);
    sVar3 = DAT_00f774;
    DAT_00f774 = sVar3 + 1;
  }
  else {
    __atomic(3);
    uVar5 = DAT_00f770;
    DAT_00f770 = uVar5 + uVar2;
    sVar3 = DAT_00f772;
    DAT_00f772 = sVar3 + (ushort)CARRY2(uVar5,uVar2);
    sVar3 = DAT_00f776;
    DAT_00f776 = sVar3 + 1;
  }
  DPP2 = *puVar1;
  DPP0 = puVar1[1];
  v_tick_div5 = v_tick_div5 + -1;
  if (v_tick_div5 == '\0') {
    uVar2 = DAT_00fd96;
    DAT_00fd96 = uVar2 | 0x10;
    v_tick_div5 = '\x05';
  }
  uVar2 = DAT_00d4f6;
  uVar2 = uVar2 & 0x3ff;
  uVar5 = DAT_00fd9e;
  if ((uVar5 & 4) == 0) {
    if (uVar2 < 0xb1) {
      DAT_00f5a5 = DAT_00f5a5 + -1;
      if (DAT_00f5a5 == '\0') {
        uVar5 = DAT_00fd9e;
        DAT_00fd9e = uVar5 | 4;
        DAT_00f5a5 = '\x06';
      }
    }
    else {
      DAT_00f5a5 = '\x03';
    }
  }
  else if (uVar2 < 0xb2) {
    DAT_00f5a5 = '\x06';
  }
  else {
    DAT_00f5a5 = DAT_00f5a5 + -1;
    if (DAT_00f5a5 == '\0') {
      uVar5 = DAT_00fd9e;
      DAT_00fd9e = uVar5 & 0xfffb;
      DAT_00f5a5 = '\x03';
    }
  }
  if (DAT_00f5a6 == '\0') {
    DAT_00f5a6 = '\b';
    DAT_00fb54 = 0;
  }
  sVar3 = DAT_00fb54;
  DAT_00fb54 = sVar3 + uVar2;
  DAT_00f5a6 = DAT_00f5a6 + -1;
  if (DAT_00f5a6 == '\0') {
    uVar2 = DAT_00fb54;
    v_adc_kl15_avg = uVar2 >> 3;
  }
  if (DAT_00f5a7 == '\0') {
    DAT_00f5a7 = '\x04';
    DAT_00fb52 = 0;
  }
  uVar2 = DAT_00d4fc;
  sVar3 = DAT_00fb52;
  DAT_00fb52 = sVar3 + (uVar2 & 0x3ff);
  DAT_00f5a7 = DAT_00f5a7 + -1;
  if (DAT_00f5a7 == '\0') {
    uVar2 = DAT_00fb52;
    v_adc_mrel_avg = uVar2 >> 2;
  }
  uVar2 = DAT_00f848;
  sVar3 = DAT_00f84a;
  DAT_00f848 = uVar2 << 1;
  DAT_00f84a = sVar3 * 2 + (ushort)(uVar2 >> 0xf);
  uVar2 = DAT_00f84c;
  sVar3 = DAT_00f84e;
  DAT_00f84c = uVar2 << 1;
  DAT_00f84e = sVar3 * 2 + (ushort)(uVar2 >> 0xf);
  uVar2 = DAT_00d4f6;
  if (0xd4 < (uVar2 & 0x3ff)) {
    sVar3 = DAT_00f848;
    DAT_00f848 = sVar3 + 1;
    sVar7 = DAT_00f84a;
    DAT_00f84a = (sVar7 + 1) - (ushort)(sVar3 != -1);
  }
  if (0x162 < (uVar2 & 0x3ff)) {
    sVar3 = DAT_00f84c;
    DAT_00f84c = sVar3 + 1;
    sVar7 = DAT_00f84e;
    DAT_00f84e = (sVar7 + 1) - (ushort)(sVar3 != -1);
  }
  uVar2 = DAT_00f850;
  sVar3 = DAT_00f852;
  DAT_00f850 = uVar2 << 1;
  DAT_00f852 = sVar3 * 2 + (ushort)(uVar2 >> 0xf);
  uVar2 = DAT_00f854;
  sVar3 = DAT_00f856;
  DAT_00f854 = uVar2 << 1;
  DAT_00f856 = sVar3 * 2 + (ushort)(uVar2 >> 0xf);
  uVar2 = DAT_00d4fc;
  if (0xd4 < (uVar2 & 0x3ff)) {
    sVar3 = DAT_00f850;
    DAT_00f850 = sVar3 + 1;
    sVar7 = DAT_00f852;
    DAT_00f852 = (sVar7 + 1) - (ushort)(sVar3 != -1);
  }
  if (0x162 < (uVar2 & 0x3ff)) {
    sVar3 = DAT_00f854;
    DAT_00f854 = sVar3 + 1;
    sVar7 = DAT_00f856;
    DAT_00f856 = (sVar7 + 1) - (ushort)(sVar3 != -1);
  }
  FUN_0001f8();
  FUN_0001b4();
  sVar3 = DAT_00f930;
  sVar7 = T1;
  if ((sVar3 == sVar7 || sVar3 - sVar7 < 0) && (uVar2 = DAT_00fda4, (uVar2 & 0x4000) != 0)) {
    FUN_0001ac();
  }
  FUN_0001b8();
  uVar2 = P8;
  if ((uVar2 & 0x10) == 0) {
    uVar2 = DAT_00fd92;
    DAT_00fd92 = uVar2 | 0x8000;
  }
  else {
    uVar2 = DAT_00fd92;
    DAT_00fd92 = uVar2 & 0x7fff;
  }
  uVar2 = v_mon_wdm_flags;
  if ((uVar2 & 0x200) != 0) {
    cVar4 = DAT_00e3d2;
    DAT_00e3d2 = cVar4 + '\x01';
  }
  uVar2 = DAT_00fda4;
  if ((uVar2 & 0x10) == 0) {
    uVar2 = DAT_00fda4;
    if ((uVar2 & 0x20) == 0) {
      DAT_00fce2 = 0xd4e0;
      __atomic(3);
      uVar2 = DAT_00fda4;
      if ((uVar2 & 0x400) == 0) {
        ADCON = 0x2af;
        uVar8 = T1;
        v_adc_scan_t1 = uVar8;
      }
      else {
        uVar2 = DAT_00fda4;
        DAT_00fda4 = uVar2 | 0x200;
      }
      uVar5 = v_sched_evt_ovf;
      uVar2 = v_os_event_pend;
      uVar6 = v_sched_evt_ovf;
      v_sched_evt_ovf = uVar6 & 0xefff | uVar5 & 0x1000 | uVar2 & 0x1000;
      uVar8 = v_os_event_pend;
      uVar5 = v_sched_evt_en;
      uVar2 = v_os_event_pend;
      v_os_event_pend = uVar2 & 0xefff | uVar5 & 0x1000;
      return;
    }
                    /* WARNING: Could not emulate address calculation at 0x0eec3c */
                    /* WARNING: Treating indirect jump as call */
    (*(code *)((uint3)*(ushort *)(DAT_00f55f + 0x4c68) | 0xe0000))();
    return;
  }
                    /* WARNING: Could not emulate address calculation at 0x0eebbe */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((uint3)*(ushort *)(DAT_00f55b + 0x4c5e) | 0xe0000))();
  return;
}


/* ---- disassembly ----
0ee992  scxt 0xfe10,#0xfc2c
0ee996  jnb 0xfd96.0x3,0x0ee9a2
0ee99a  add 0xfe74,#0x177
0ee99e  bclr 0xfd96.0x3
0ee9a0  jmpr cc_UC,0x0ee9a8
0ee9a2  LAB_0ee9a2: add 0xfe74,#0x177
0ee9a6  bset 0xfd96.0x3
0ee9a8  LAB_0ee9a8: sub 0xc0b0,0xff1e
0ee9ac  jnb 0xfd96.0xb,0x0ee9e6
0ee9b0  bset 0xff9e.0x6
0ee9b2  bfldh 0xff50,#0x4f,#0x43
0ee9b6  bfldl 0xff50,#0x0,#0x0
0ee9ba  extr #0x1
0ee9bc  bset 0xff7c.0x6
0ee9be  bfldh 0xff20,#0x4f,#0x43
0ee9c2  bfldl 0xff20,#0x0,#0x0
0ee9c6  mov r0,0xd4fc
0ee9ca  and r0,#0x3ff
0ee9ce  shr r0,#0x2
0ee9d0  movb 0xe7d4,RL0
0ee9d4  movb RL0,0xfeaf
0ee9d8  movb 0xe7d3,RL0
0ee9dc  cmp 0xff1e,0xe7e4
0ee9e0  jmpr cc_EQ,0x0ee9e6
0ee9e2  sub 0xe7e4,0xff1e
0ee9e6  LAB_0ee9e6: sub 0xc100,0xff1e
0ee9ea  mov r0,0xd4e6
0ee9ee  and r0,#0x3ff
0ee9f2  shr r0,#0x2
0ee9f4  scxt 0xfe00,#0x3c
0ee9f8  scxt 0xfe04,#0x3f
0ee9fc  add r0,r0
0ee9fe  mov r1,0xf76a
0eea02  add r0,r1
0eea04  mov r1,[r0]
0eea06  cmp r1,0xf766
0eea0a  jmpr cc_ULE,0x0eea10
0eea0c  mov 0xf766,r1
0eea10  LAB_0eea10: cmp r1,0xf768
0eea14  jmpr cc_NC,0x0eea1a
0eea16  mov 0xf768,r1
0eea1a  LAB_0eea1a: jb 0xfd92.0xb,0x0eea2e
0eea1e  atomic #0x3
0eea20  add 0xf76c,r1
0eea24  addc 0xf76e,0xff1c
0eea28  sub 0xf774,0xff1e
0eea2c  jmpr cc_UC,0x0eea3c
0eea2e  LAB_0eea2e: atomic #0x3
0eea30  add 0xf770,r1
0eea34  addc 0xf772,0xff1c
0eea38  sub 0xf776,0xff1e
0eea3c  LAB_0eea3c: pop 0xfe04
0eea3e  pop 0xfe00
0eea40  addb 0xf4f6,0xff1e
0eea44  jmpr cc_NE,0x0eea4e
0eea46  bset 0xfd96.0x4
0eea48  movb RL0,#0x5
0eea4a  movb 0xf4f6,RL0
0eea4e  LAB_0eea4e: mov r0,0xd4f6
0eea52  and r0,#0x3ff
0eea56  jnb 0xfd9e.0x2,0x0eea78
0eea5a  cmp r0,#0xb1
0eea5e  jmpr cc_ULE,0x0eea70
0eea60  addb 0xf5a5,0xff1e
0eea64  jmpr cc_NE,0x0eea94
0eea66  bclr 0xfd9e.0x2
0eea68  movb RL1,#0x3
0eea6a  movb 0xf5a5,RL1
0eea6e  jmpr cc_UC,0x0eea94
0eea70  LAB_0eea70: movb RL1,#0x6
0eea72  movb 0xf5a5,RL1
0eea76  jmpr cc_UC,0x0eea94
0eea78  LAB_0eea78: cmp r0,#0xb1
0eea7c  jmpr cc_NC,0x0eea8e
0eea7e  addb 0xf5a5,0xff1e
0eea82  jmpr cc_NE,0x0eea94
0eea84  bset 0xfd9e.0x2
0eea86  movb RL1,#0x6
0eea88  movb 0xf5a5,RL1
0eea8c  jmpr cc_UC,0x0eea94
0eea8e  LAB_0eea8e: movb RL1,#0x3
0eea90  movb 0xf5a5,RL1
0eea94  LAB_0eea94: cmpb 0xff1c,0xf5a6
0eea98  jmpr cc_NE,0x0eeaa4
0eea9a  movb RL1,#0x8
0eea9c  movb 0xf5a6,RL1
0eeaa0  mov 0xfb54,0xff1c
0eeaa4  LAB_0eeaa4: add 0xfb54,r0
0eeaa8  addb 0xf5a6,0xff1e
0eeaac  jmpr cc_NE,0x0eeab8
0eeaae  mov r0,0xfb54
0eeab2  shr r0,#0x3
0eeab4  mov 0xfb4e,r0
0eeab8  LAB_0eeab8: cmpb 0xff1c,0xf5a7
0eeabc  jmpr cc_NE,0x0eeac8
0eeabe  movb RL1,#0x4
0eeac0  movb 0xf5a7,RL1
0eeac4  mov 0xfb52,0xff1c
0eeac8  LAB_0eeac8: mov r0,0xd4fc
0eeacc  and r0,#0x3ff
0eead0  add 0xfb52,r0
0eead4  addb 0xf5a7,0xff1e
0eead8  jmpr cc_NE,0x0eeae4
0eeada  mov r0,0xfb52
0eeade  shr r0,#0x2
0eeae0  mov 0xfb50,r0
0eeae4  LAB_0eeae4: mov r1,0xf848
0eeae8  mov r0,0xf84a
0eeaec  shl r0,#0x1
0eeaee  shl r1,#0x1
0eeaf0  addc r0,#0x0
0eeaf2  mov 0xf848,r1
0eeaf6  mov 0xf84a,r0
0eeafa  mov r1,0xf84c
0eeafe  mov r0,0xf84e
0eeb02  shl r0,#0x1
0eeb04  shl r1,#0x1
0eeb06  addc r0,#0x0
0eeb08  mov 0xf84c,r1
0eeb0c  mov 0xf84e,r0
0eeb10  mov r0,0xd4f6
0eeb14  and r0,#0x3ff
0eeb18  cmp r0,#0xd5
0eeb1c  jmpr cc_C,0x0eeb26
0eeb1e  sub 0xf848,0xff1e
0eeb22  subc 0xf84a,0xff1e
0eeb26  LAB_0eeb26: cmp r0,#0x163
0eeb2a  jmpr cc_C,0x0eeb34
0eeb2c  sub 0xf84c,0xff1e
0eeb30  subc 0xf84e,0xff1e
0eeb34  LAB_0eeb34: mov r1,0xf850
0eeb38  mov r0,0xf852
0eeb3c  shl r0,#0x1
0eeb3e  shl r1,#0x1
0eeb40  addc r0,#0x0
0eeb42  mov 0xf850,r1
0eeb46  mov 0xf852,r0
0eeb4a  mov r1,0xf854
0eeb4e  mov r0,0xf856
0eeb52  shl r0,#0x1
0eeb54  shl r1,#0x1
0eeb56  addc r0,#0x0
0eeb58  mov 0xf854,r1
0eeb5c  mov 0xf856,r0
0eeb60  mov r0,0xd4fc
0eeb64  and r0,#0x3ff
0eeb68  cmp r0,#0xd5
0eeb6c  jmpr cc_C,0x0eeb76
0eeb6e  sub 0xf850,0xff1e
0eeb72  subc 0xf852,0xff1e
0eeb76  LAB_0eeb76: cmp r0,#0x163
0eeb7a  jmpr cc_C,0x0eeb84
0eeb7c  sub 0xf854,0xff1e
0eeb80  subc 0xf856,0xff1e
0eeb84  LAB_0eeb84: trap #0x0001f8
0eeb86  trap #0x0001b4
0eeb88  mov r0,0xf930
0eeb8c  sub r0,0xfe52
0eeb90  cmp r0,#0x0
0eeb92  jmpr cc_SGT,0x0eeb9a
0eeb94  jnb 0xfda4.0xe,0x0eeb9a
0eeb98  trap #0x0001ac
0eeb9a  LAB_0eeb9a: trap #0x0001b8
0eeb9c  jb 0xffd4.0x4,0x0eeba4
0eeba0  bset 0xfd92.0xf
0eeba2  jmpr cc_UC,0x0eeba6
0eeba4  LAB_0eeba4: bclr 0xfd92.0xf
0eeba6  LAB_0eeba6: jnb 0xfd9a.0x9,0x0eebb4
0eebaa  movbz r0,0xe3d2
0eebae  add r0,#0x1
0eebb0  movb 0xe3d2,RL0
0eebb4  LAB_0eebb4: jb 0xfda4.0x4,0x0eebba
0eebb8  jmpr cc_UC,0x0eec32
0eebba  LAB_0eebba: movbz r0,0xf55b
0eebbe  mov r0,[r0+#0x4c5e]
0eebc2  jmpi cc_UC,[r0]
0eec32  LAB_0eec32: jb 0xfda4.0x5,0x0eec38
0eec36  jmpr cc_UC,0x0eecb0
0eec38  LAB_0eec38: movbz r0,0xf55f
0eec3c  mov r0,[r0+#0x4c68]
0eec40  jmpi cc_UC,[r0]
0eecb0  LAB_0eecb0: nop
0eecb2  mov r0,#0xd4e0
0eecb6  mov 0xfce2,r0
0eecba  atomic #0x3
0eecbc  jnb 0xfda4.0xa,0x0eecc4
0eecc0  bset 0xfda4.0x9
0eecc2  jmpr cc_UC,0x0eeccc
0eecc4  LAB_0eecc4: mov 0xffa0,#0x2af
0eecc8  mov 0xf926,0xfe52
0eeccc  LAB_0eeccc: bor 0xfd04.0xc,0xfd00.0xc
0eecd0  bmov 0xfd00.0xc,0xfd02.0xc
0eecd4  pop 0xfe10
0eecd6  reti
*/
