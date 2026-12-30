// cool_fan_diag_task @ 0a86a4  (986 bytes)

/* WARNING: Removing unreachable block (ram,0x0a891c) */
/* WARNING: Removing unreachable block (ram,0x0a8906) */
/* WARNING: Removing unreachable block (ram,0x0a877a) */
/* WARNING: Removing unreachable block (ram,0x0a870c) */
/* WARNING: Removing unreachable block (ram,0x0a8790) */
/* WARNING: Removing unreachable block (ram,0x0a86f6) */
/* Diagnoses P7.6 cooling fan smart-FET driver faults (0xF858/5A/5C/5E/60 bit 11: S2G/S2B/OL) for
   PWM mode (DTC 0x5A, duty 0xF1997..96 -> 0xFD28.0, 0xE0E1) and relay mode (DTC 0x5B -> 0xFD28.1)
    */

void cool_fan_diag_task(void)

{
  short sVar1;
  ushort uVar2;
  ushort uVar3;
  undefined2 uVar4;
  ushort uVar5;
  byte bVar6;
  
  uVar2 = v_mon_flags_fd18;
  if (((uVar2 & 2) == 0) || (uVar2 = v_mon_flags_fd22, (uVar2 & 0x20) == 0)) {
    uVar2 = PSW;
    PSW = uVar2 & 0xffbf;
  }
  else {
    uVar2 = PSW;
    PSW = uVar2 | 0x40;
  }
  uVar2 = PSW;
  uVar2 = (uVar2 & 0x40) >> 6;
  if ((uVar2 == 0) || (uVar3 = v_fan_evap_flags_fd28, (uVar3 & 4) != 0)) {
    obd_inh_ubatt_copy_a();
    uVar3 = DAT_00f860;
    if ((uVar3 & 0x800) == 0) {
      uVar3 = v_fan_flags_fd26;
      if (((((uVar3 & 0x4000) == 0) && (uVar3 = DAT_00fdaa, (uVar3 & 0x4000) != 0)) &&
          (uVar3 = DAT_00fd96, (uVar3 & 4) == 0)) &&
         (((bVar6 = v_fan_duty_ramp, DAT_0f1997 < bVar6 && (bVar6 < DAT_0f1996)) ||
          (uVar3 = DAT_00f85e, (uVar3 & 0x800) != 0)))) {
        bVar6 = 0x10;
        uVar3 = DAT_00f85e;
        if ((uVar3 & 0x800) != 0) {
          uVar3 = DAT_00f858;
          if ((uVar3 & 0x800) == 0) {
            uVar3 = DAT_00f85a;
            if ((uVar3 & 0x800) == 0) {
              uVar3 = DAT_00f85c;
              if ((uVar3 & 0x800) != 0) {
                bVar6 = 0x14;
                uVar3 = DAT_00f85c;
                DAT_00f85c = uVar3 & 0xf7ff;
              }
            }
            else {
              bVar6 = 0x12;
              uVar3 = DAT_00f85a;
              DAT_00f85a = uVar3 & 0xf7ff;
            }
          }
          else {
            bVar6 = 0x11;
            uVar3 = DAT_00f858;
            DAT_00f858 = uVar3 & 0xf7ff;
          }
        }
      }
      else {
        bVar6 = 0;
      }
    }
    else {
      bVar6 = 0;
    }
    sVar1 = (short)(bVar6 & 0x10) >> 4;
    *(ushort *)((uint3)((ushort)PTR_DAT_0926a0 & 0x3fff) + 0xf0000) =
         *(ushort *)((uint3)((ushort)PTR_DAT_0926a0 & 0x3fff) + 0xf0000) & 0xffef | sVar1 << 4;
    if ((sVar1 != 0) &&
       (((*(ushort *)((uint3)((ushort)PTR_DAT_0926a0 & 0x3fff) + 0xf0000) & 0x200) == 0 ||
        ((bVar6 & 0xf) != 0)))) {
      obd_fault_report_deb(0x5a,bVar6,DAT_0f1720,DAT_0f1776,1);
    }
    uVar3 = PSW;
    uVar5 = PSW;
    PSW = uVar5 & 0xffbf | ((uVar3 & 8) >> 3 ^ 1) << 6;
    uVar5 = PSW;
    uVar3 = v_fan_evap_flags_fd28;
    v_fan_evap_flags_fd28 = uVar3 & 0xfffe | (uVar5 & 0x40) >> 6;
    v_fan_diag_stat =
         (byte)*(undefined2 *)((uint3)((ushort)PTR_DAT_0926a0 & 0x3fff) + 0xf0000) & 0xf;
    uVar3 = v_diag_hist_flags;
    if ((uVar3 & 1) == 0) {
      obd_inh_ubatt_copy_b();
      uVar3 = DAT_00f860;
      if ((uVar3 & 0x800) == 0) {
        uVar3 = v_fan_flags_fd26;
        if (((((uVar3 & 0x8000) == 0) && (uVar3 = DAT_00fdaa, (uVar3 & 0x4000) != 0)) &&
            (uVar3 = DAT_00fd96, (uVar3 & 4) != 0)) &&
           ((uVar3 = v_fan_flags_fd26, (uVar3 & 0x80) != 0 ||
            (uVar3 = DAT_00f85e, (uVar3 & 0x800) != 0)))) {
          bVar6 = 0x10;
          uVar3 = DAT_00f85e;
          if ((uVar3 & 0x800) != 0) {
            uVar3 = DAT_00f858;
            if ((uVar3 & 0x800) == 0) {
              uVar3 = DAT_00f85a;
              if (((uVar3 & 0x800) != 0) || (uVar3 = DAT_00f85c, (uVar3 & 0x800) != 0)) {
                bVar6 = 0x12;
                uVar3 = DAT_00f85a;
                DAT_00f85a = uVar3 & 0xf7ff;
                uVar3 = DAT_00f85c;
                DAT_00f85c = uVar3 & 0xf7ff;
              }
            }
            else {
              bVar6 = 0x11;
              uVar3 = DAT_00f858;
              DAT_00f858 = uVar3 & 0xf7ff;
            }
          }
        }
        else {
          uVar3 = DAT_00f858;
          DAT_00f858 = uVar3 & 0xf7ff;
          uVar3 = DAT_00f85a;
          DAT_00f85a = uVar3 & 0xf7ff;
          uVar3 = DAT_00f85c;
          DAT_00f85c = uVar3 & 0xf7ff;
          bVar6 = 0;
        }
      }
      else {
        bVar6 = 0;
      }
      sVar1 = (short)(bVar6 & 0x10) >> 4;
      *(ushort *)((uint3)((ushort)PTR_DAT_0926aa & 0x3fff) + 0xf0000) =
           *(ushort *)((uint3)((ushort)PTR_DAT_0926aa & 0x3fff) + 0xf0000) & 0xffef | sVar1 << 4;
      if ((sVar1 != 0) &&
         (((*(ushort *)((uint3)((ushort)PTR_DAT_0926aa & 0x3fff) + 0xf0000) & 0x200) == 0 ||
          ((bVar6 & 0xf) != 0)))) {
        obd_fault_report_deb(0x5b,bVar6,DAT_0f171f,DAT_0f1775,1);
        uVar4 = PSW;
      }
      uVar4 = PSW;
      uVar3 = PSW;
      uVar5 = PSW;
      PSW = uVar5 & 0xffbf | ((uVar3 & 8) >> 3 ^ 1) << 6;
      uVar4 = v_fan_evap_flags_fd28;
      uVar5 = PSW;
      uVar3 = v_fan_evap_flags_fd28;
      v_fan_evap_flags_fd28 = uVar3 & 0xfffd | ((uVar5 & 0x40) >> 6) << 1;
      DAT_00e0e2 = (byte)*(undefined2 *)((uint3)((ushort)PTR_DAT_0926aa & 0x3fff) + 0xf0000) & 0xf;
    }
    else {
      *(ushort *)((uint3)((ushort)PTR_DAT_0926aa & 0x3fff) + 0xf0000) =
           *(ushort *)((uint3)((ushort)PTR_DAT_0926aa & 0x3fff) + 0xf0000) & 0xffef | 0x10;
      if ((*(ushort *)((uint3)((ushort)PTR_DAT_0926aa & 0x3fff) + 0xf0000) & 0x200) == 0) {
        obd_fault_report_deb(0x5b,0x10,1,1,1);
        uVar4 = PSW;
      }
      uVar4 = PSW;
      uVar3 = PSW;
      uVar5 = PSW;
      PSW = uVar5 & 0xffbf | ((uVar3 & 8) >> 3 ^ 1) << 6;
      uVar4 = v_fan_evap_flags_fd28;
      uVar5 = PSW;
      uVar3 = v_fan_evap_flags_fd28;
      v_fan_evap_flags_fd28 = uVar3 & 0xfffd | ((uVar5 & 0x40) >> 6) << 1;
    }
  }
  else {
    uVar3 = DAT_00fd96;
    if ((uVar3 & 4) != 0) {
      uVar3 = PSW;
      uVar5 = PSW;
      PSW = uVar5 & 0xffbf | ((uVar3 & 8) >> 3 ^ 1) << 6;
      uVar3 = PSW;
      if ((uVar3 & 0x40) == 0) {
        *(ushort *)((uint3)((ushort)PTR_DAT_0926a0 & 0x3fff) + 0xf0000) =
             *(ushort *)((uint3)((ushort)PTR_DAT_0926a0 & 0x3fff) + 0xf0000) & 0xffef | 0x10;
        if ((*(ushort *)((uint3)((ushort)PTR_DAT_0926a0 & 0x3fff) + 0xf0000) & 0x200) == 0) {
          obd_fault_report_deb(0x5a,0x10,1,1,1);
          uVar4 = PSW;
        }
        uVar4 = PSW;
        uVar3 = PSW;
        uVar5 = PSW;
        PSW = uVar5 & 0xffbf | ((uVar3 & 8) >> 3 ^ 1) << 6;
        uVar4 = v_fan_evap_flags_fd28;
        uVar5 = PSW;
        uVar3 = v_fan_evap_flags_fd28;
        v_fan_evap_flags_fd28 = uVar3 & 0xfffe | (uVar5 & 0x40) >> 6;
        goto LAB_0a8a74;
      }
    }
    uVar3 = DAT_00fd96;
    if ((uVar3 & 4) == 0) {
      uVar3 = PSW;
      uVar5 = PSW;
      PSW = uVar5 & 0xffbf | ((uVar3 & 8) >> 3 ^ 1) << 6;
      uVar3 = PSW;
      if ((uVar3 & 0x40) == 0) {
        *(ushort *)((uint3)((ushort)PTR_DAT_0926aa & 0x3fff) + 0xf0000) =
             *(ushort *)((uint3)((ushort)PTR_DAT_0926aa & 0x3fff) + 0xf0000) & 0xffef | 0x10;
        if ((*(ushort *)((uint3)((ushort)PTR_DAT_0926aa & 0x3fff) + 0xf0000) & 0x200) == 0) {
          obd_fault_report_deb(0x5b,0x10,1,1,1);
          uVar4 = PSW;
        }
        uVar4 = PSW;
        uVar3 = PSW;
        uVar5 = PSW;
        PSW = uVar5 & 0xffbf | ((uVar3 & 8) >> 3 ^ 1) << 6;
        uVar4 = v_fan_evap_flags_fd28;
        uVar5 = PSW;
        uVar3 = v_fan_evap_flags_fd28;
        v_fan_evap_flags_fd28 = uVar3 & 0xfffd | ((uVar5 & 0x40) >> 6) << 1;
      }
    }
  }
LAB_0a8a74:
  uVar4 = v_fan_evap_flags_fd28;
  uVar3 = v_fan_evap_flags_fd28;
  v_fan_evap_flags_fd28 = uVar3 & 0xfffb | uVar2 << 2;
  return;
}


/* ---- disassembly ----
0a86a4  mov [-r0],r9
0a86a6  mov [-r0],r6
0a86a8  jnb 0xfd18.0x1,0x0a86b8
0a86ac  jmpr cc_UC,0x0a86ae
0a86ae  LAB_0a86ae: jnb 0xfd22.0x5,0x0a86b8
0a86b2  jmpr cc_UC,0x0a86b4
0a86b4  LAB_0a86b4: bset 0xff10.0x6
0a86b6  jmpr cc_UC,0x0a86ba
0a86b8  LAB_0a86b8: bclr 0xff10.0x6
0a86ba  LAB_0a86ba: bmov r9.0x0,0xff10.0x6
0a86be  jb r9.0x0,0x0a86c6
0a86c2  jmpa cc_UC,0x0a87ce
0a86c6  LAB_0a86c6: jnb 0xfd28.0x2,0x0a86ce
0a86ca  jmpa cc_UC,0x0a87ce
0a86ce  LAB_0a86ce: jnb 0xfd96.0x2,0x0a874a
0a86d2  mov r4,0x66a0
0a86d6  mov r5,[r4]
0a86d8  shr r5,#0x5
0a86da  and r5,#0x1
0a86dc  cmp r5,#0x0
0a86de  bmovn 0xff10.0x6,0xff10.0x3
0a86e2  jb 0xff10.0x6,0x0a874a
0a86e6  movb RL6,#0x10
0a86ea  mov r5,[r4]
0a86ec  bfldl r5,#0x10,#0x10
0a86f0  mov [r4],r5
0a86f2  mov r4,#0x1
0a86f4  cmp r4,#0x0
0a86f6  jmpr cc_EQ,0x0a8730
0a86f8  jmpr cc_UC,0x0a86fa
0a86fa  LAB_0a86fa: mov r4,0x66a0
0a86fe  mov r5,[r4]
0a8700  jnb r5.0x9,0x0a8712
0a8704  jmpr cc_UC,0x0a8706
0a8706  LAB_0a8706: mov r4,#0x1
0a8708  cmp r4,#0x0
0a870a  jmpr cc_NE,0x0a870e
0a870c  jmpr cc_UC,0x0a8712
0a870e  LAB_0a870e: movb RL4,#0x0
0a8710  jmpr cc_UC,0x0a872c
0a8712  LAB_0a8712: mov r4,#0x1
0a8714  mov [-r0],r4
0a8716  mov r12,#0x5a
0a871a  movbz r13,RL6
0a871c  mov r14,r4
0a871e  mov r15,r4
0a8720  calls 0x0ae28c
0a8724  add r0,#0x2
0a8726  movb RL4,#0x0
0a8728  bmov r4.0x0,0xff10.0x6
0a872c  LAB_0a872c: movbs r4,RL4
0a872e  jmpr cc_UC,0x0a873c
0a8730  LAB_0a8730: mov r4,0x66a0
0a8734  mov r5,[r4]
0a8736  shr r5,#0x8
0a8738  and r5,#0x1
0a873a  mov r4,r5
0a873c  LAB_0a873c: cmp r4,#0x0
0a873e  bmovn 0xff10.0x6,0xff10.0x3
0a8742  bmov 0xfd28.0x0,0xff10.0x6
0a8746  jmpa cc_UC,0x0a8a74
0a874a  LAB_0a874a: jnb 0xfd96.0x2,0x0a8752
0a874e  jmpa cc_UC,0x0a8a74
0a8752  LAB_0a8752: mov r4,0x66aa
0a8756  mov r5,[r4]
0a8758  shr r5,#0x5
0a875a  and r5,#0x1
0a875c  cmp r5,#0x0
0a875e  bmovn 0xff10.0x6,0xff10.0x3
0a8762  jnb 0xff10.0x6,0x0a876a
0a8766  jmpa cc_UC,0x0a8a74
0a876a  LAB_0a876a: movb RL6,#0x10
0a876e  mov r5,[r4]
0a8770  bfldl r5,#0x10,#0x10
0a8774  mov [r4],r5
0a8776  mov r4,#0x1
0a8778  cmp r4,#0x0
0a877a  jmpr cc_EQ,0x0a87b4
0a877c  jmpr cc_UC,0x0a877e
0a877e  LAB_0a877e: mov r4,0x66aa
0a8782  mov r5,[r4]
0a8784  jnb r5.0x9,0x0a8796
0a8788  jmpr cc_UC,0x0a878a
0a878a  LAB_0a878a: mov r4,#0x1
0a878c  cmp r4,#0x0
0a878e  jmpr cc_NE,0x0a8792
0a8790  jmpr cc_UC,0x0a8796
0a8792  LAB_0a8792: movb RL4,#0x0
0a8794  jmpr cc_UC,0x0a87b0
0a8796  LAB_0a8796: mov r4,#0x1
0a8798  mov [-r0],r4
0a879a  mov r12,#0x5b
0a879e  movbz r13,RL6
0a87a0  mov r14,r4
0a87a2  mov r15,r4
0a87a4  calls 0x0ae28c
0a87a8  add r0,#0x2
0a87aa  movb RL4,#0x0
0a87ac  bmov r4.0x0,0xff10.0x6
0a87b0  LAB_0a87b0: movbs r4,RL4
0a87b2  jmpr cc_UC,0x0a87c0
0a87b4  LAB_0a87b4: mov r4,0x66aa
0a87b8  mov r5,[r4]
0a87ba  shr r5,#0x8
0a87bc  and r5,#0x1
0a87be  mov r4,r5
0a87c0  LAB_0a87c0: cmp r4,#0x0
0a87c2  bmovn 0xff10.0x6,0xff10.0x3
0a87c6  bmov 0xfd28.0x1,0xff10.0x6
0a87ca  jmpa cc_UC,0x0a8a74
0a87ce  LAB_0a87ce: calls 0x09ffa8
0a87d2  mov r4,0xf860
0a87d6  and r4,#0x800
0a87da  cmp r4,#0x0
0a87dc  jmpr cc_NE,0x0a8868
0a87de  jb 0xfd26.0xe,0x0a8864
0a87e2  jnb 0xfdaa.0xe,0x0a8864
0a87e6  jb 0xfd96.0x2,0x0a8864
0a87ea  movb RL4,0xe0c6
0a87ee  cmpb RL4,0x1997
0a87f2  jmpr cc_ULE,0x0a87fa
0a87f4  cmpb RL4,0x1996
0a87f8  jmpr cc_C,0x0a8806
0a87fa  LAB_0a87fa: mov r4,0xf85e
0a87fe  and r4,#0x800
0a8802  cmp r4,#0x0
0a8804  jmpr cc_EQ,0x0a8864
0a8806  LAB_0a8806: movb RL6,#0x10
0a880a  mov r4,0xf85e
0a880e  and r4,#0x800
0a8812  cmp r4,#0x0
0a8814  jmpr cc_EQ,0x0a886a
0a8816  mov r4,0xf858
0a881a  and r4,#0x800
0a881e  cmp r4,#0x0
0a8820  jmpr cc_EQ,0x0a8830
0a8822  movb RL6,#0x11
0a8826  mov r4,#0xf7ff
0a882a  and 0xf858,r4
0a882e  jmpr cc_UC,0x0a886a
0a8830  LAB_0a8830: mov r4,0xf85a
0a8834  and r4,#0x800
0a8838  cmp r4,#0x0
0a883a  jmpr cc_EQ,0x0a884a
0a883c  movb RL6,#0x12
0a8840  mov r4,#0xf7ff
0a8844  and 0xf85a,r4
0a8848  jmpr cc_UC,0x0a886a
0a884a  LAB_0a884a: mov r4,0xf85c
0a884e  and r4,#0x800
0a8852  cmp r4,#0x0
0a8854  jmpr cc_EQ,0x0a886a
0a8856  movb RL6,#0x14
0a885a  mov r4,#0xf7ff
0a885e  and 0xf85c,r4
0a8862  jmpr cc_UC,0x0a886a
0a8864  LAB_0a8864: movb RL6,#0x0
0a8866  jmpr cc_UC,0x0a886a
0a8868  LAB_0a8868: movb RL6,#0x0
0a886a  LAB_0a886a: movbz r4,RL6
0a886c  and r4,#0x10
0a8870  ashr r4,#0x4
0a8872  mov r5,0x66a0
0a8876  and r4,#0x1
0a8878  shl r4,#0x4
0a887a  mov r2,[r5]
0a887c  and r2,#0xffef
0a8880  or r2,r4
0a8882  shr r4,#0x4
0a8884  mov [r5],r2
0a8886  cmp r4,#0x0
0a8888  jmpr cc_EQ,0x0a88ca
0a888a  jmpr cc_UC,0x0a888c
0a888c  LAB_0a888c: mov r4,0x66a0
0a8890  mov r5,[r4]
0a8892  jnb r5.0x9,0x0a88a8
0a8896  jmpr cc_UC,0x0a8898
0a8898  LAB_0a8898: movbz r4,RL6
0a889a  and r4,#0xf
0a889e  cmp r4,#0x0
0a88a0  jmpr cc_NE,0x0a88a8
0a88a2  jmpr cc_UC,0x0a88a4
0a88a4  LAB_0a88a4: movb RL4,#0x0
0a88a6  jmpr cc_UC,0x0a88c6
0a88a8  LAB_0a88a8: mov r4,#0x1
0a88aa  mov [-r0],r4
0a88ac  mov r12,#0x5a
0a88b0  movbz r13,RL6
0a88b2  movbz r14,0x1720
0a88b6  movbz r15,0x1776
0a88ba  calls 0x0ae28c
0a88be  add r0,#0x2
0a88c0  movb RL4,#0x0
0a88c2  bmov r4.0x0,0xff10.0x6
0a88c6  LAB_0a88c6: movbs r4,RL4
0a88c8  jmpr cc_UC,0x0a88d6
0a88ca  LAB_0a88ca: mov r4,0x66a0
0a88ce  mov r5,[r4]
0a88d0  shr r5,#0x8
0a88d2  and r5,#0x1
0a88d4  mov r4,r5
0a88d6  LAB_0a88d6: cmp r4,#0x0
0a88d8  bmovn 0xff10.0x6,0xff10.0x3
0a88dc  bmov 0xfd28.0x0,0xff10.0x6
0a88e0  mov r4,0x66a0
0a88e4  mov r5,[r4]
0a88e6  and r5,#0xf
0a88ea  movb 0xe0e1,RL5
0a88ee  jnb 0xfdf2.0x0,0x0a895a
0a88f2  movb RL6,#0x10
0a88f6  mov r5,0x66aa
0a88fa  mov r2,[r5]
0a88fc  bfldl r2,#0x10,#0x10
0a8900  mov [r5],r2
0a8902  mov r4,#0x1
0a8904  cmp r4,#0x0
0a8906  jmpr cc_EQ,0x0a8940
0a8908  jmpr cc_UC,0x0a890a
0a890a  LAB_0a890a: mov r4,0x66aa
0a890e  mov r5,[r4]
0a8910  jnb r5.0x9,0x0a8922
0a8914  jmpr cc_UC,0x0a8916
0a8916  LAB_0a8916: mov r4,#0x1
0a8918  cmp r4,#0x0
0a891a  jmpr cc_NE,0x0a891e
0a891c  jmpr cc_UC,0x0a8922
0a891e  LAB_0a891e: movb RL4,#0x0
0a8920  jmpr cc_UC,0x0a893c
0a8922  LAB_0a8922: mov r4,#0x1
0a8924  mov [-r0],r4
0a8926  mov r12,#0x5b
0a892a  movbz r13,RL6
0a892c  mov r14,r4
0a892e  mov r15,r4
0a8930  calls 0x0ae28c
0a8934  add r0,#0x2
0a8936  movb RL4,#0x0
0a8938  bmov r4.0x0,0xff10.0x6
0a893c  LAB_0a893c: movbs r4,RL4
0a893e  jmpr cc_UC,0x0a894c
0a8940  LAB_0a8940: mov r4,0x66aa
0a8944  mov r5,[r4]
0a8946  shr r5,#0x8
0a8948  and r5,#0x1
0a894a  mov r4,r5
0a894c  LAB_0a894c: cmp r4,#0x0
0a894e  bmovn 0xff10.0x6,0xff10.0x3
0a8952  bmov 0xfd28.0x1,0xff10.0x6
0a8956  jmpa cc_UC,0x0a8a74
0a895a  LAB_0a895a: calls 0x09ffae
0a895e  mov r4,0xf860
0a8962  and r4,#0x800
0a8966  cmp r4,#0x0
0a8968  jmpr cc_NE,0x0a89ee
0a896a  jb 0xfd26.0xf,0x0a89da
0a896e  jnb 0xfdaa.0xe,0x0a89da
0a8972  jnb 0xfd96.0x2,0x0a89da
0a8976  jb 0xfd26.0x7,0x0a8986
0a897a  mov r4,0xf85e
0a897e  and r4,#0x800
0a8982  cmp r4,#0x0
0a8984  jmpr cc_EQ,0x0a89da
0a8986  LAB_0a8986: movb RL6,#0x10
0a898a  mov r4,0xf85e
0a898e  and r4,#0x800
0a8992  cmp r4,#0x0
0a8994  jmpr cc_EQ,0x0a89f0
0a8996  mov r4,0xf858
0a899a  and r4,#0x800
0a899e  cmp r4,#0x0
0a89a0  jmpr cc_EQ,0x0a89b0
0a89a2  movb RL6,#0x11
0a89a6  mov r4,#0xf7ff
0a89aa  and 0xf858,r4
0a89ae  jmpr cc_UC,0x0a89f0
0a89b0  LAB_0a89b0: mov r4,0xf85a
0a89b4  and r4,#0x800
0a89b8  cmp r4,#0x0
0a89ba  jmpr cc_NE,0x0a89c8
0a89bc  mov r4,0xf85c
0a89c0  and r4,#0x800
0a89c4  cmp r4,#0x0
0a89c6  jmpr cc_EQ,0x0a89f0
0a89c8  LAB_0a89c8: movb RL6,#0x12
0a89cc  mov r4,#0xf7ff
0a89d0  and 0xf85a,r4
0a89d4  and 0xf85c,r4
0a89d8  jmpr cc_UC,0x0a89f0
0a89da  LAB_0a89da: mov r4,#0xf7ff
0a89de  and 0xf858,r4
0a89e2  and 0xf85a,r4
0a89e6  and 0xf85c,r4
0a89ea  movb RL6,#0x0
0a89ec  jmpr cc_UC,0x0a89f0
0a89ee  LAB_0a89ee: movb RL6,#0x0
0a89f0  LAB_0a89f0: movbz r4,RL6
0a89f2  and r4,#0x10
0a89f6  ashr r4,#0x4
0a89f8  mov r5,0x66aa
0a89fc  and r4,#0x1
0a89fe  shl r4,#0x4
0a8a00  mov r2,[r5]
0a8a02  and r2,#0xffef
0a8a06  or r2,r4
0a8a08  shr r4,#0x4
0a8a0a  mov [r5],r2
0a8a0c  cmp r4,#0x0
0a8a0e  jmpr cc_EQ,0x0a8a50
0a8a10  jmpr cc_UC,0x0a8a12
0a8a12  LAB_0a8a12: mov r4,0x66aa
0a8a16  mov r5,[r4]
0a8a18  jnb r5.0x9,0x0a8a2e
0a8a1c  jmpr cc_UC,0x0a8a1e
0a8a1e  LAB_0a8a1e: movbz r4,RL6
0a8a20  and r4,#0xf
0a8a24  cmp r4,#0x0
0a8a26  jmpr cc_NE,0x0a8a2e
0a8a28  jmpr cc_UC,0x0a8a2a
0a8a2a  LAB_0a8a2a: movb RL4,#0x0
0a8a2c  jmpr cc_UC,0x0a8a4c
0a8a2e  LAB_0a8a2e: mov r4,#0x1
0a8a30  mov [-r0],r4
0a8a32  mov r12,#0x5b
0a8a36  movbz r13,RL6
0a8a38  movbz r14,0x171f
0a8a3c  movbz r15,0x1775
0a8a40  calls 0x0ae28c
0a8a44  add r0,#0x2
0a8a46  movb RL4,#0x0
0a8a48  bmov r4.0x0,0xff10.0x6
0a8a4c  LAB_0a8a4c: movbs r4,RL4
0a8a4e  jmpr cc_UC,0x0a8a5c
0a8a50  LAB_0a8a50: mov r4,0x66aa
0a8a54  mov r5,[r4]
0a8a56  shr r5,#0x8
0a8a58  and r5,#0x1
0a8a5a  mov r4,r5
0a8a5c  LAB_0a8a5c: cmp r4,#0x0
0a8a5e  bmovn 0xff10.0x6,0xff10.0x3
0a8a62  bmov 0xfd28.0x1,0xff10.0x6
0a8a66  mov r4,0x66aa
0a8a6a  mov r5,[r4]
0a8a6c  and r5,#0xf
0a8a70  movb 0xe0e2,RL5
0a8a74  LAB_0a8a74: bmov 0xfd28.0x2,r9.0x0
0a8a78  mov r6,[r0+]
0a8a7a  mov r9,[r0+]
0a8a7c  rets
*/
