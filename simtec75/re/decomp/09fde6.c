// ign_isr_cc4_bogus @ 09fde6  (360 bytes)

/* WARNING: Removing unreachable block (ram,0x09fef0) */
/* BOGUS function start (mid-instruction inside ign_isr_cc4 state 0x0A at 0x9FDE2); delete */

void ign_isr_cc4_bogus(void)

{
  short sVar1;
  undefined2 uVar2;
  ushort uVar3;
  ushort uVar4;
  undefined1 uVar5;
  byte bVar6;
  
  v_coil_on_bits = 0;
  if (&stack0x0000 == (undefined1 *)0x0) {
    T2CON = 0;
  }
  v_pwr_flags = v_pwr_flags & 0xffef;
  if ((DAT_00fd88 & 0x1000) != 0) {
    DAT_00fd88 = DAT_00fd88 & 0xefff;
    uVar4 = (ushort)v_spark_q_rd;
    sVar1 = *(short *)(&v_spark_q_id + uVar4);
    uVar3 = uVar4;
    while (sVar1 != 0) {
      uVar3 = uVar3 + 2 & 7;
      uVar2 = *(undefined2 *)(&v_spark_q_time + uVar3);
      *(undefined2 *)(&v_spark_q_time + uVar3) = *(undefined2 *)(&v_spark_q_time + uVar4);
      *(undefined2 *)(&v_spark_q_time + uVar4) = uVar2;
      sVar1 = *(short *)(&v_spark_q_id + uVar3);
      *(undefined2 *)(&v_spark_q_id + uVar3) = *(undefined2 *)(&v_spark_q_id + uVar4);
      *(short *)(&v_spark_q_id + uVar4) = sVar1;
    }
    *(undefined2 *)(&v_spark_q_time + uVar4) = T8;
    SSCEIC = SSCEIC | 0x80;
  }
  if (((DAT_00fd88 & 0x100) == 0) && ((v_pwr_flags & 0x200) != 0)) {
    DAT_00cd35 = 0;
    P2 = P2 & 0xffef;
    DAT_00fd88 = DAT_00fd88 & 0xefff;
    bVar6 = v_coil_on_bits & 0xfe;
    v_coil_on_bits = v_coil_on_bits & 0xfe;
    if (bVar6 == 0) {
      T2CON = 0;
    }
    uVar5 = DAT_00cd35;
    if ((v_pwr_flags & 0x200) != 0) {
      DAT_00cd35 = 1;
      uVar5 = 1;
      if ((char)USHORT_09370e != '\0') {
        if ((v_pwr_flags & 1) == 0) {
          bVar6 = -('\\' - (char)T0);
          if ((char)bVar6 < '\0') {
            bVar6 = bVar6 + 0x78;
          }
        }
        else {
          bVar6 = -(' ' - (char)T0);
          if ((char)bVar6 < '\0') {
            bVar6 = bVar6 + 0x78;
          }
        }
        uVar5 = DAT_00cd35;
        if (bVar6 < (byte)(prog_crk_cfg._1_1_ + 0x2dU)) {
          v_ign_state = 0x10;
          CC4 = DAT_00f6ee + T1;
          CCM1 = CCM1 & 0xfff1 | 0xf;
          if ((CC4 == T1) || (CC4 - T1 < 0)) {
            CC4IC = CC4IC | 0x80;
          }
          DAT_00cd35 = 1;
          ign_isr_epilogue();
          return;
        }
      }
    }
  }
  else {
    uVar5 = DAT_00cd35;
    if ((DAT_00fd88 & 0x100) == 0) {
      T3 = 0;
      DAT_00f710 = 0;
      v_pwr_flags = v_pwr_flags | 0x10;
      DAT_00f70e = v_t1_ovf;
      if (T1 < 0) {
        if ((-1 - T1 < 0) && (__atomic(2), (T1IC & 0x80) == 0)) {
          DAT_00f70e = v_t1_ovf + -1;
        }
      }
      else {
        __atomic(2);
        if ((T1IC & 0x80) != 0) {
          DAT_00f70e = v_t1_ovf + 1;
        }
      }
      DAT_00f70c = T1;
      __atomic(1);
      T3CON = T3CON & 0xffab | 0xff;
    }
  }
  DAT_00cd35 = uVar5;
  uVar3 = v_pwr_flags & 1 ^ (v_pwr_flags & 0x100) >> 8;
  v_pwr_flags = v_pwr_flags & 0xfffe | uVar3;
  DAT_00fd88 = DAT_00fd88 & 0xfeff;
  if (uVar3 == 0) {
    CC4 = 0x5c;
  }
  else {
    CC4 = 0x20;
  }
  CCM1 = CCM1 & 0xfff9 | 0xf;
  v_ign_state = 0;
  ign_isr_epilogue();
  return;
}


/* ---- disassembly ----
09fde6  subcb RL6,[r1+]
09fde8  bclr r0.0x0
09fdea  movb 0xcd39,RL0
09fdee  cmp r0,#0x0
09fdf0  jmpr cc_NE,0x09fdf6
09fdf2  mov 0xff40,#0x0
09fdf6  LAB_09fdf6: bclr 0xfd8a.0x4
09fdf8  jnb 0xfd88.0xc,0x09fe40
09fdfc  bclr 0xfd88.0xc
09fdfe  movbz r5,0xcd32
09fe02  mov r0,[r5+#0xf704]
09fe06  cmp r0,#0x0
09fe08  jmpr cc_EQ,0x09fe34
09fe0a  mov r6,r5
09fe0c  LAB_09fe0c: add r6,#0x2
09fe0e  and r6,#0x7
09fe10  mov r1,[r5+#0xf6fc]
09fe14  mov r0,[r6+#0xf6fc]
09fe18  mov [r6+#0xf6fc],r1
09fe1c  mov [r5+#0xf6fc],r0
09fe20  mov r1,[r5+#0xf704]
09fe24  mov r0,[r6+#0xf704]
09fe28  mov [r6+#0xf704],r1
09fe2c  mov [r5+#0xf704],r0
09fe30  cmp r0,#0x0
09fe32  jmpr cc_NE,0x09fe0c
09fe34  LAB_09fe34: mov r0,0xf052
09fe38  mov [r5+#0xf6fc],r0
09fe3c  extr #0x1
09fe3e  bset 0xff76.0x7
09fe40  LAB_09fe40: jb 0xfd88.0x8,0x09fe52
09fe44  jnb 0xfd8a.0x9,0x09fe52
09fe48  mov r1,0xfe52
09fe4c  movb 0xcd35,0xff1c
09fe50  jmpr cc_UC,0x09febe
09fe52  LAB_09fe52: jb 0xfd88.0x8,0x09fe9a
09fe56  mov 0xfe42,0xff1c
09fe5a  mov 0xf710,0xff1c
09fe5e  bset 0xfd8a.0x4
09fe60  mov r9,0xfe52
09fe64  jmpr cc_N,0x09fe74
09fe66  atomic #0x2
09fe68  mov r0,0xf956
09fe6c  jnb 0xff9e.0x7,0x09fe8c
09fe70  add r0,#0x1
09fe72  jmpr cc_UC,0x09fe8c
09fe74  LAB_09fe74: mov r0,0xf956
09fe78  cmp 0xff1e,0xfe52
09fe7c  jmpr cc_NN,0x09fe8c
09fe7e  atomic #0x2
09fe80  jnb 0xff9e.0x7,0x09fe86
09fe84  jmpr cc_UC,0x09fe8c
09fe86  LAB_09fe86: mov r0,0xf956
09fe8a  sub r0,#0x1
09fe8c  LAB_09fe8c: mov 0xf70c,r9
09fe90  mov 0xf70e,r0
09fe94  atomic #0x1
09fe96  bfldl 0xff42,#0x54,#0xff
09fe9a  LAB_09fe9a: jmpr cc_UC,0x09fe9c
09fe9c  caseD_e: bxor 0xfd8a.0x0,0xfd8a.0x8
09fea0  bclr 0xfd88.0x8
09fea2  jnb 0xfd8a.0x0,0x09feac
09fea6  mov 0xfe88,#0x20
09feaa  jmpr cc_UC,0x09feb0
09feac  LAB_09feac: mov 0xfe88,#0x5c
09feb0  LAB_09feb0: bfldl 0xff54,#0x6,#0xf
09feb4  movb RL5,#0x0
09feb6  movb 0xcd2a,RL5
09feba  jmpa cc_UC,0x09ffda
09febe  caseD_c: bclr 0xffc0.0x4
09fec0  bclr 0xfd88.0xc
09fec2  movbz r0,0xcd39
09fec6  bclr r0.0x0
09fec8  movb 0xcd39,RL0
09fecc  cmp r0,#0x0
09fece  jmpr cc_NE,0x09fed4
09fed0  mov 0xff40,#0x0
09fed4  LAB_09fed4: jnb 0xfd8a.0x9,0x09ff2c
09fed8  subb 0xcd35,0xff1e
09fedc  movb RL0,0xcd35
09fee0  cmpb RL0,0xb70e
09fee4  jmpr cc_UGT,0x09ff2c
09fee6  mov r5,0xfe52
09feea  sub r5,r1
09feec  cmp r5,#0x2bf2
09fef0  jmpr cc_NC,0x09ff2c
09fef2  movb RL0,0xb70d
09fef6  addb RL0,#0x2d
09fefa  jb 0xfd8a.0x0,0x09ff16
09fefe  movb RH5,#0x5c
09ff02  caseD_b3: subb RH5,0xfe50
09ff06  negb RH5
09ff08  cmpb RH5,#0x0
09ff0a  jmpr cc_SGE,0x09ff10
09ff0c  addb RH5,#0x78
09ff10  LAB_09ff10: cmpb RH5,RL0
09ff12  jmpr cc_C,0x09ff2e
09ff14  jmpr cc_UC,0x09ff2c
09ff16  LAB_09ff16: movb RH5,#0x20
09ff1a  subb RH5,0xfe50
09ff1e  negb RH5
09ff20  cmpb RH5,#0x0
09ff22  jmpr cc_SGE,0x09ff28
09ff24  addb RH5,#0x78
09ff28  LAB_09ff28: cmpb RH5,RL0
09ff2a  jmpr cc_C,0x09ff2e
09ff2c  LAB_09ff2c: jmpr cc_UC,0x09fe9c
09ff2e  LAB_09ff2e: movb RL5,#0x10
09ff32  movb 0xcd2a,RL5
09ff36  mov 0xfe88,0xf6ee
09ff3a  add 0xfe88,0xfe52
09ff3e  bfldl 0xff54,#0xe,#0xf
09ff42  cmp 0xfe88,0xfe52
09ff46  jmpr cc_EQ,0x09ff4a
09ff48  jmpr cc_NN,0x09ff4c
09ff4a  LAB_09ff4a: bset 0xff80.0x7
09ff4c  LAB_09ff4c: jmpr cc_UC,0x09ffda
*/
