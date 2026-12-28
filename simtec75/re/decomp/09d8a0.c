// crk_ang_segment @ 09d8a0  (402 bytes)

/* WARNING: Removing unreachable block (ram,0x09d96a) */
/* CORRECTS the older row. Runs at teeth 2, 32, 62 and 92, every half turn: time of the half turn in
   0xF730/0xF732, slow flag 0xFD8E.8 when it is over 60 ms (below 500 rpm, 09d978), engine stopped
   when it is over 1 s (30 rpm); changes over the sensor averages, moves the cylinder number on
   (0xCD43, 0xE000), raises event 14 (tasks per half turn) and sets 0xF744 */

void crk_ang_segment(void)

{
  bool bVar1;
  uint uVar2;
  undefined1 *puVar3;
  short sVar4;
  ushort uVar5;
  undefined2 in_MDH;
  undefined2 in_MDL;
  undefined2 in_MDC;
  
  uVar5 = CC15;
  if ((v_crk_flags2 & 4) == 0) {
    sVar4 = v_t1_ovf;
    if ((short)CC15 < 0) {
      if ((-1 - T1 < 0) && (__atomic(2), (T1IC & 0x80) == 0)) {
        sVar4 = v_t1_ovf + -1;
      }
    }
    else {
      __atomic(2);
      if ((T1IC & 0x80) != 0) {
        sVar4 = v_t1_ovf + 1;
      }
    }
    if ((v_crk_flags2 & 0x2000) == 0) {
      bVar1 = CC15 < v_seg_stamp_t1;
      uVar5 = CC15 - v_seg_stamp_t1;
      v_seg_stamp_t1 = CC15;
      puVar3 = (undefined1 *)((sVar4 - DAT_00f736) - (ushort)bVar1);
      uVar2 = CONCAT22(puVar3,uVar5);
      DAT_00f736 = sVar4;
    }
    else {
      v_crk_flags2 = v_crk_flags2 & 0xdfff;
      v_seg_stamp_t1 = CC15;
      DAT_00f736 = sVar4;
      *(undefined2 *)(CC15 - 2) = in_MDC;
      *(undefined2 *)(uVar5 - 4) = in_MDH;
      *(undefined2 *)(uVar5 - 6) = in_MDL;
      uVar5 = *(short *)(DAT_00fcfe + -2) - *(short *)(DAT_00fcfe + -4);
      if (0x15 < uVar5) {
        v_tooth_period = uVar5;
      }
      uVar2 = (uint)v_tooth_period * 0x1e;
      uVar5 = (ushort)uVar2;
      sVar4 = (short)(uVar2 >> 0x10);
      if ((sVar4 == 0) && ((uVar2 & 0xc000) == 0)) {
        v_seg_period_t5 = uVar5 << 2;
      }
      else {
        v_seg_period_t5 = -1;
      }
      puVar3 = (undefined1 *)(sVar4 + 6);
    }
    if ((puVar3 == (undefined1 *)0x0) && (uVar5 < 0x2bf3)) {
      if ((v_crk_flags2 & 0x100) != 0) {
        v_crk_flags2 = v_crk_flags2 & 0xfeff;
        CRIC = 0;
      }
    }
    else {
      if ((v_crk_flags2 & 0x100) == 0) {
        v_crk_flags2 = v_crk_flags2 | 0x100;
        CRIC = 0x73;
      }
      if (((undefined1 *)&DAT_070001 < puVar3) &&
         (((undefined1 *)&DAT_070003 <= puVar3 || (0xdc6c < uVar5)))) {
        S0EIC = S0EIC | 0xff;
        T6IC = T6IC | 0xff;
        __atomic(1);
        CC13IC = CC13IC | 0xff;
        __atomic(1);
        CC15IC = CC15IC | 0xff;
        T5IC = T5IC | 0xff;
        CRIC = CRIC | 0xff;
        T6CON = T6CON & 0xffbf;
        T5CON = T5CON & 0xffbf;
        T01CON = T01CON & 0xffbf;
        T78CON = T78CON & 0xffbf;
        v_crk_flags = v_crk_flags & 0xffbf | 8;
        v_crk_flags3 = v_crk_flags3 & 0xfffe;
        uVar2 = 0xffffffff;
        v_crk_flags2 = v_crk_flags2 & 0xffef;
        v_seg_period_t5 = -1;
      }
    }
  }
  else {
    uVar2 = CONCAT22(DAT_00f786,v_cam_seg_time);
  }
  DAT_00f732 = (undefined2)(uVar2 >> 0x10);
  v_seg_time_t1 = (undefined2)uVar2;
  uVar5 = ((DAT_00fd18 & 2) >> 1 ^ 1) << 1;
  if ((DAT_00fd18 & 1) == 0) {
    DAT_00fcb8 = 0;
    DAT_00fcba = 0;
    DAT_00fcbc = 0;
    DAT_00fd18 = DAT_00fd18 & 0xfffd | uVar5 | 1;
  }
  else {
    DAT_00fcb2 = 0;
    DAT_00fcb4 = 0;
    DAT_00fcb6 = 0;
    DAT_00fd18 = DAT_00fd18 & 0xfffc | uVar5;
  }
  v_seg_cyl = v_seg_cyl_isr;
  v_seg_cyl_isr = *(undefined1 *)(v_seg_cyl_isr + 0xb552);
  v_sched_evt_overrun =
       v_sched_evt_overrun & 0xbfff | v_sched_evt_overrun & 0x4000 | v_sched_evt_pend & 0x4000;
  v_sched_evt_pend = v_sched_evt_pend & 0xbfff | v_sched_evt_enable & 0x4000;
  v_tooth_period_x120 = v_seg_period_t5;
  FUN_09daf2();
  return;
}


/* ---- disassembly ----
09d8a0  jnb 0xfd8e.0x2,0x09d8a8
09d8a4  jmpa cc_UC,0x09d9d6
09d8a8  LAB_09d8a8: mov r0,0xfe9e
09d8ac  jmpr cc_N,0x09d8bc
09d8ae  atomic #0x2
09d8b0  mov r1,0xf956
09d8b4  jnb 0xff9e.0x7,0x09d8d4
09d8b8  add r1,#0x1
09d8ba  jmpr cc_UC,0x09d8d4
09d8bc  LAB_09d8bc: mov r1,0xf956
09d8c0  cmp 0xff1e,0xfe52
09d8c4  jmpr cc_NN,0x09d8d4
09d8c6  atomic #0x2
09d8c8  jnb 0xff9e.0x7,0x09d8ce
09d8cc  jmpr cc_UC,0x09d8d4
09d8ce  LAB_09d8ce: mov r1,0xf956
09d8d2  sub r1,#0x1
09d8d4  LAB_09d8d4: jnb 0xfd8e.0xd,0x09d94c
09d8d8  bclr 0xfd8e.0xd
09d8da  mov 0xf734,r0
09d8de  mov 0xf736,r1
09d8e2  scxt 0xff0e,#0x0
09d8e6  push 0xfe0c
09d8e8  push 0xfe0e
09d8ea  mov r0,0xfcfe
09d8ee  mov r1,[r0+#0xfffc]
09d8f2  mov r0,[r0+#0xfffe]
09d8f6  sub r0,r1
09d8f8  cmp r0,#0x16
09d8fc  jmpr cc_NC,0x09d904
09d8fe  mov r0,0xf77c
09d902  jmpr cc_UC,0x09d908
09d904  LAB_09d904: mov 0xf77c,r0
09d908  LAB_09d908: mov r1,#0x1e
09d90c  mulu r0,r1
09d90e  mov r5,0xfe0e
09d912  mov r0,0xfe0c
09d916  mov 0xf730,r5
09d91a  mov 0xf732,r0
09d91e  cmp r0,0xff1c
09d922  jmpr cc_NE,0x09d932
09d924  mov r1,r5
09d926  and r1,#0xc000
09d92a  jmpr cc_NE,0x09d932
09d92c  mov r1,r5
09d92e  shl r1,#0x2
09d930  jmpr cc_UC,0x09d93c
09d932  LAB_09d932: mov 0xf788,0xff1e
09d936  mov 0xf744,0xff1e
09d93a  jmpr cc_UC,0x09d944
09d93c  LAB_09d93c: mov 0xf788,r1
09d940  mov 0xf744,r1
09d944  LAB_09d944: pop 0xfe0e
09d946  pop 0xfe0c
09d948  pop 0xff0e
09d94a  jmpr cc_UC,0x09d968
09d94c  LAB_09d94c: mov r5,r0
09d94e  sub r5,0xf734
09d952  mov 0xf734,r0
09d956  mov r0,r1
09d958  subc r0,0xf736
09d95c  mov 0xf736,r1
09d960  mov 0xf730,r5
09d964  mov 0xf732,r0
09d968  LAB_09d968: cmp r0,#0x0
09d96a  jmpr cc_C,0x09d9ca
09d96c  jmpr cc_UGT,0x09d974
09d96e  cmp r5,#0x2bf2
09d972  jmpr cc_ULE,0x09d9ca
09d974  LAB_09d974: jb 0xfd8e.0x8,0x09d97e
09d978  bset 0xfd8e.0x8
09d97a  mov 0xff6a,#0x73
09d97e  LAB_09d97e: cmp r0,#0x2
09d980  jmpr cc_C,0x09d9e6
09d982  jmpr cc_UGT,0x09d98a
09d984  cmp r5,#0xdc6c
09d988  jmpr cc_ULE,0x09d9e6
09d98a  LAB_09d98a: extr #0x1
09d98c  bfldl 0xff70,#0x0,#0xff
09d990  bfldl 0xff68,#0x0,#0xff
09d994  atomic #0x1
09d996  bfldl 0xff92,#0x0,#0xff
09d99a  atomic #0x1
09d99c  bfldl 0xff96,#0x0,#0xff
09d9a0  bfldl 0xff66,#0x0,#0xff
09d9a4  bfldl 0xff6a,#0x0,#0xff
09d9a8  bclr 0xff48.0x6
09d9aa  bclr 0xff46.0x6
09d9ac  bclr 0xff50.0x6
09d9ae  bclr 0xff20.0x6
09d9b0  bclr 0xfd8c.0x6
09d9b2  bset 0xfd8c.0x3
09d9b4  bclr 0xfd90.0x0
09d9b6  mov 0xf730,0xff1e
09d9ba  mov 0xf732,0xff1e
09d9be  bclr 0xfd8e.0x4
09d9c0  mov 0xf788,0xff1e
09d9c4  mov 0xf744,0xff1e
09d9c8  jmpr cc_UC,0x09d9e6
09d9ca  LAB_09d9ca: jnb 0xfd8e.0x8,0x09d9e6
09d9ce  bclr 0xfd8e.0x8
09d9d0  mov 0xff6a,#0x0
09d9d4  jmpr cc_UC,0x09d9e6
09d9d6  LAB_09d9d6: mov r0,0xf784
09d9da  mov 0xf730,r0
09d9de  mov r0,0xf786
09d9e2  mov 0xf732,r0
09d9e6  LAB_09d9e6: bmovn 0xfd18.0x1,0xfd18.0x1
09d9ea  jb 0xfd18.0x0,0x09d9fe
09d9ee  mov 0xfcb8,0xff1c
09d9f2  mov 0xfcba,0xff1c
09d9f6  mov 0xfcbc,0xff1c
09d9fa  bset 0xfd18.0x0
09d9fc  jmpr cc_UC,0x09da0c
09d9fe  LAB_09d9fe: mov 0xfcb2,0xff1c
09da02  mov 0xfcb4,0xff1c
09da06  mov 0xfcb6,0xff1c
09da0a  bclr 0xfd18.0x0
09da0c  LAB_09da0c: movbz r0,0xcd43
09da10  extp 0x3, #0x1
09da14  movb 0x2000,RL0
09da18  movb RL0,[r0+#0xb552]
09da1c  caseD_8d: movb 0xcd43,RL0
09da20  bor 0xfdf8.0xe,0xfdf4.0xe
09da24  bmov 0xfdf4.0xe,0xfdf6.0xe
09da28  mov r0,0xf788
09da2c  mov 0xf744,r0
09da30  jmpr cc_UC,0x09daf2
*/
