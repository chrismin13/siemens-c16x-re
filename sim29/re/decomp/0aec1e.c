// obd_slot_emit_dtcs @ 0aec1e  (1016 bytes)

/* Decodes stored DTC slot into P/C/B/U code(s) via cal record 0x92316[id].cal_ptr (or misfire table
   0xF0D0E..25) and appends via 0aeba0 or checks match */

undefined2 obd_slot_emit_dtcs(short param_1,short param_2,char param_3,char param_4)

{
  ushort uVar1;
  short sVar2;
  ushort uVar3;
  ushort uVar4;
  byte bVar5;
  undefined2 uVar6;
  ushort uVar7;
  
  sVar2 = *(short *)((uint3)(param_1 + 2U & 0x3fff) + 0xf0000);
  uVar1 = *(ushort *)((uint3)(param_1 + 4U & 0x3fff) + 0xf0000);
  uVar7 = *(ushort *)((uint3)(ushort)(sVar2 * 10) + 0x9231e) & 0xf;
  uVar6 = 0;
  DAT_00f68e = 0;
  if (param_4 != '\x01') {
    if (uVar7 == 3) {
      if (sVar2 == 0x79) {
        uVar4 = v_obd_misf_cyl_pend;
        uVar3 = v_obd_misf_cyl_conf;
        DAT_00cb00 = uVar4 | uVar3;
      }
      else if (sVar2 == 0x7a) {
        uVar4 = DAT_00c652;
        uVar3 = DAT_00c64c;
        DAT_00cb02 = uVar4 | uVar3;
      }
      else if (sVar2 == 0x7b) {
        uVar4 = DAT_00c654;
        uVar3 = DAT_00c64e;
        DAT_00cb04 = uVar4 | uVar3;
      }
    }
    else {
      DAT_00cafe = uVar1 >> 1 & 0xf | uVar1 >> 0xc;
    }
  }
  if (uVar7 == 3) {
    if (sVar2 == 0x79) {
      uVar7 = DAT_00cb00;
    }
    else if (sVar2 == 0x7a) {
      uVar7 = DAT_00cb02;
    }
    else {
      uVar7 = DAT_00cb04;
    }
    if (param_3 == '\x01') {
      if (param_4 == '\0') {
        if (((uVar7 & 0x1000) == 0) || (param_2 != (short)PTR_DAT_0f0d18)) {
          if (((uVar7 & 0x2000) == 0) || (param_2 != DAT_0f0d16)) {
            bVar5 = 0;
            do {
              if (((1 << (ushort)bVar5 & uVar7) != 0) &&
                 (param_2 == *(short *)((uint3)bVar5 * 2 + 0xf0d0e))) {
                DAT_00f68e = *(undefined2 *)((uint3)bVar5 * 2 + 0xf0d1a);
                return 1;
              }
              bVar5 = bVar5 + 1;
            } while (bVar5 < 4);
          }
          else {
            uVar6 = 1;
            DAT_00f68e = DAT_0f0d22;
          }
        }
        else {
          uVar6 = 1;
          DAT_00f68e = DAT_0f0d24;
        }
      }
      else if (param_4 == '\x01') {
        if ((uVar7 & 0x1000) != 0) {
          DAT_00f68e = (short)PTR_DAT_0f0d18;
          uVar6 = obd_dtc_buf_append((short)PTR_DAT_0f0d18,uVar1,param_1);
        }
        if ((uVar7 & 0x2000) != 0) {
          DAT_00f68e = DAT_0f0d16;
          uVar6 = obd_dtc_buf_append(DAT_0f0d16,uVar1,param_1);
        }
        bVar5 = 0;
        do {
          if ((1 << (ushort)bVar5 & uVar7) != 0) {
            uVar6 = *(undefined2 *)((uint3)bVar5 * 2 + 0xf0d0e);
            DAT_00f68e = uVar6;
            uVar6 = obd_dtc_buf_append(uVar6,uVar1,param_1);
          }
          bVar5 = bVar5 + 1;
        } while (bVar5 < 4);
      }
    }
    else if (param_4 == '\0') {
      if (((uVar7 & 0x1000) == 0) || (param_2 != DAT_0f0d24)) {
        if (((uVar7 & 0x2000) == 0) || (param_2 != DAT_0f0d22)) {
          bVar5 = 0;
          do {
            if (((1 << (ushort)bVar5 & uVar7) != 0) &&
               (param_2 == *(short *)((uint3)bVar5 * 2 + 0xf0d1a))) {
              DAT_00f68e = *(undefined2 *)((uint3)bVar5 * 2 + 0xf0d0e);
              return 1;
            }
            bVar5 = bVar5 + 1;
          } while (bVar5 < 4);
        }
        else {
          uVar6 = 1;
          DAT_00f68e = DAT_0f0d16;
        }
      }
      else {
        uVar6 = 1;
        DAT_00f68e = (short)PTR_DAT_0f0d18;
      }
    }
    else if (param_4 == '\x01') {
      if ((uVar7 & 0x1000) != 0) {
        DAT_00f68e = DAT_0f0d24;
        uVar6 = obd_dtc_buf_append(DAT_0f0d24,uVar1,param_1);
      }
      if ((uVar7 & 0x2000) != 0) {
        DAT_00f68e = DAT_0f0d22;
        uVar6 = obd_dtc_buf_append(DAT_0f0d22,uVar1,param_1);
      }
      bVar5 = 0;
      do {
        if ((1 << (ushort)bVar5 & uVar7) != 0) {
          uVar6 = *(undefined2 *)((uint3)bVar5 * 2 + 0xf0d1a);
          DAT_00f68e = uVar6;
          uVar6 = obd_dtc_buf_append(uVar6,uVar1,param_1);
        }
        bVar5 = bVar5 + 1;
      } while (bVar5 < 4);
    }
  }
  else if (param_3 == '\x01') {
    if (param_4 == '\0') {
      bVar5 = 0;
      do {
        uVar1 = DAT_00cafe;
        if (((1 << (ushort)bVar5 & uVar1) != 0) &&
           (uVar1 = sVar2 * 10 + 0x631a,
           param_2 == *(short *)(*(short *)((uint3)(uVar1 & 0x3fff) + 0xf0000) + (ushort)bVar5 * 2))
           ) {
          DAT_00f68e = *(undefined2 *)
                        ((uint3)(*(short *)((uint3)(uVar1 & 0x3fff) + 0xf0000) + 10U & 0x3fff) +
                        0xf0000);
          return 1;
        }
        bVar5 = bVar5 + 1;
      } while (bVar5 < 4);
    }
    else if (param_4 == '\x01') {
      bVar5 = 0;
      do {
        uVar7 = DAT_00cafe;
        if ((1 << (ushort)bVar5 & uVar7) != 0) {
          DAT_00f68e = *(undefined2 *)
                        ((uint3)(*(short *)((uint3)(ushort)(sVar2 * 10) + 0x9231a) +
                                 (ushort)bVar5 * 2 & 0x3fff) + 0xf0000);
          uVar6 = DAT_00f68e;
          uVar6 = obd_dtc_buf_append(uVar6,uVar1,param_1);
        }
        bVar5 = bVar5 + 1;
      } while (bVar5 < 4);
    }
  }
  else if (param_4 == '\0') {
    bVar5 = 0;
    do {
      uVar1 = DAT_00cafe;
      if (((1 << (ushort)bVar5 & uVar1) != 0) &&
         (uVar1 = sVar2 * 10 + 0x631a,
         param_2 == *(short *)(*(short *)((uint3)(uVar1 & 0x3fff) + 0xf0000) + (ushort)bVar5 * 2)))
      {
        DAT_00f68e = *(undefined2 *)
                      ((uint3)(*(short *)((uint3)(uVar1 & 0x3fff) + 0xf0000) + 8U & 0x3fff) +
                      0xf0000);
        return 1;
      }
      bVar5 = bVar5 + 1;
    } while (bVar5 < 4);
  }
  else if (param_4 == '\x01') {
    bVar5 = 0;
    do {
      uVar7 = DAT_00cafe;
      if ((1 << (ushort)bVar5 & uVar7) != 0) {
        DAT_00f68e = *(undefined2 *)
                      ((uint3)(*(short *)((uint3)(ushort)(sVar2 * 10) + 0x9231a) + (ushort)bVar5 * 2
                              & 0x3fff) + 0xf0000);
        uVar6 = DAT_00f68e;
        uVar6 = obd_dtc_buf_append(uVar6,uVar1,param_1);
      }
      bVar5 = bVar5 + 1;
    } while (bVar5 < 4);
  }
  return uVar6;
}


/* ---- disassembly ----
0aec1e  mov [-r0],r15
0aec20  mov [-r0],r14
0aec22  mov [-r0],r13
0aec24  mov [-r0],r12
0aec26  mov [-r0],r9
0aec28  mov [-r0],r8
0aec2a  mov [-r0],r7
0aec2c  mov [-r0],r6
0aec2e  sub r0,#0xa
0aec32  mov r4,[r12+#0x2]
0aec36  mov [r0],r4
0aec38  mov r5,r12
0aec3a  add r5,#0x4
0aec3c  mov r2,[r5]
0aec3e  mov [r0+#0x2],r2
0aec42  mov r5,r4
0aec44  shl r5,#0x2
0aec46  add r5,r4
0aec48  shl r5,#0x1
0aec4a  mov r3,[r5+#0x631e]
0aec4e  and r3,#0xf
0aec52  mov [r0+#0x4],r3
0aec56  mov r8,#0x0
0aec58  mov 0xf68e,0xff1c
0aec5c  mov r4,r15
0aec5e  cmpb RL4,#0x1
0aec60  jmpr cc_EQ,0x0aecc0
0aec62  cmp r3,#0x3
0aec64  jmpr cc_NE,0x0aec98
0aec66  mov r4,[r0]
0aec68  cmp r4,#0x79
0aec6c  jmpr cc_EQ,0x0aecb4
0aec6e  cmp r4,#0x7a
0aec72  jmpr cc_NE,0x0aec82
0aec74  mov r5,0xc652
0aec78  or r5,0xc64c
0aec7c  mov 0xcb02,r5
0aec80  jmpr cc_UC,0x0aecc0
0aec82  LAB_0aec82: mov r4,[r0]
0aec84  cmp r4,#0x7b
0aec88  jmpr cc_NE,0x0aecc0
0aec8a  mov r5,0xc654
0aec8e  or r5,0xc64e
0aec92  mov 0xcb04,r5
0aec96  jmpr cc_UC,0x0aecc0
0aec98  LAB_0aec98: mov r4,[r0+#0x2]
0aec9c  shr r4,#0x1
0aec9e  and r4,#0xf
0aeca2  mov r5,[r0+#0x2]
0aeca6  shr r5,#0xc
0aeca8  and r5,#0xf
0aecac  or r4,r5
0aecae  mov 0xcafe,r4
0aecb2  jmpr cc_UC,0x0aecc0
0aecb4  LAB_0aecb4: mov r4,0xc650
0aecb8  or r4,0xc64a
0aecbc  mov 0xcb00,r4
0aecc0  LAB_0aecc0: mov r4,[r0+#0x4]
0aecc4  cmp r4,#0x3
0aecc6  jmpa cc_EQ,0x0aee06
0aecca  movb RL4,[r0+#0x16]
0aecce  cmpb RL4,#0x1
0aecd0  jmpr cc_NE,0x0aed6c
0aecd2  movb RL5,[r0+#0x18]
0aecd6  cmpb RL5,#0x0
0aecd8  jmpr cc_EQ,0x0aece2
0aecda  cmpb RL5,#0x1
0aecdc  jmpr cc_EQ,0x0aed22
0aecde  jmpa cc_UC,0x0af002
0aece2  LAB_0aece2: movb RL7,#0x0
0aece4  LAB_0aece4: movbz r4,RL7
0aece6  mov r5,#0x1
0aece8  shl r5,r4
0aecea  and r5,0xcafe
0aecee  cmp r5,#0x0
0aecf0  jmpr cc_EQ,0x0aed62
0aecf2  mov r1,#0x631a
0aecf6  mov r4,[r0]
0aecf8  mov r5,r4
0aecfa  shl r5,#0x2
0aecfc  add r5,r4
0aecfe  shl r5,#0x1
0aed00  add r1,r5
0aed02  mov r2,[r1]
0aed04  movbz r5,RL7
0aed06  shl r5,#0x1
0aed08  add r2,r5
0aed0a  mov r5,[r0+#0x14]
0aed0e  cmp r5,[r2]
0aed10  jmpr cc_NE,0x0aed62
0aed12  mov r8,#0x1
0aed14  mov r2,[r1]
0aed16  mov r3,[r2+#0xa]
0aed1a  mov 0xf68e,r3
0aed1e  jmpa cc_UC,0x0af002
0aed22  LAB_0aed22: movb RL7,#0x0
0aed24  LAB_0aed24: movbz r4,RL7
0aed26  mov r5,#0x1
0aed28  shl r5,r4
0aed2a  and r5,0xcafe
0aed2e  cmp r5,#0x0
0aed30  jmpr cc_EQ,0x0aed58
0aed32  mov r4,[r0]
0aed34  mov r5,r4
0aed36  shl r5,#0x2
0aed38  add r5,r4
0aed3a  shl r5,#0x1
0aed3c  mov r2,[r5+#0x631a]
0aed40  movbz r5,RL7
0aed42  shl r5,#0x1
0aed44  add r2,r5
0aed46  mov 0xf68e,[r2]
0aed4a  mov r5,0xf68e
0aed4e  mov [-r0],r5
0aed50  calls 0x0aeba0
0aed54  add r0,#0x2
0aed56  mov r8,r4
0aed58  LAB_0aed58: addb RL7,#0x1
0aed5a  cmpb RL7,#0x4
0aed5c  jmpr cc_C,0x0aed24
0aed5e  jmpa cc_UC,0x0af002
0aed62  LAB_0aed62: addb RL7,#0x1
0aed64  cmpb RL7,#0x4
0aed66  jmpr cc_C,0x0aece4
0aed68  jmpa cc_UC,0x0af002
0aed6c  LAB_0aed6c: movb RL4,[r0+#0x18]
0aed70  cmpb RL4,#0x0
0aed72  jmpr cc_EQ,0x0aed7c
0aed74  cmpb RL4,#0x1
0aed76  jmpr cc_EQ,0x0aedbc
0aed78  jmpa cc_UC,0x0af002
0aed7c  LAB_0aed7c: movb RL7,#0x0
0aed7e  LAB_0aed7e: movbz r4,RL7
0aed80  mov r5,#0x1
0aed82  shl r5,r4
0aed84  and r5,0xcafe
0aed88  cmp r5,#0x0
0aed8a  jmpr cc_EQ,0x0aedfc
0aed8c  mov r1,#0x631a
0aed90  mov r4,[r0]
0aed92  mov r5,r4
0aed94  shl r5,#0x2
0aed96  add r5,r4
0aed98  shl r5,#0x1
0aed9a  add r1,r5
0aed9c  mov r2,[r1]
0aed9e  movbz r5,RL7
0aeda0  shl r5,#0x1
0aeda2  add r2,r5
0aeda4  mov r5,[r0+#0x14]
0aeda8  cmp r5,[r2]
0aedaa  jmpr cc_NE,0x0aedfc
0aedac  mov r8,#0x1
0aedae  mov r2,[r1]
0aedb0  mov r3,[r2+#0x8]
0aedb4  mov 0xf68e,r3
0aedb8  jmpa cc_UC,0x0af002
0aedbc  LAB_0aedbc: movb RL7,#0x0
0aedbe  LAB_0aedbe: movbz r4,RL7
0aedc0  mov r5,#0x1
0aedc2  shl r5,r4
0aedc4  and r5,0xcafe
0aedc8  cmp r5,#0x0
0aedca  jmpr cc_EQ,0x0aedf2
0aedcc  mov r4,[r0]
0aedce  mov r5,r4
0aedd0  shl r5,#0x2
0aedd2  add r5,r4
0aedd4  shl r5,#0x1
0aedd6  mov r2,[r5+#0x631a]
0aedda  movbz r5,RL7
0aeddc  shl r5,#0x1
0aedde  add r2,r5
0aede0  mov 0xf68e,[r2]
0aede4  mov r5,0xf68e
0aede8  mov [-r0],r5
0aedea  calls 0x0aeba0
0aedee  add r0,#0x2
0aedf0  mov r8,r4
0aedf2  LAB_0aedf2: addb RL7,#0x1
0aedf4  cmpb RL7,#0x4
0aedf6  jmpr cc_C,0x0aedbe
0aedf8  jmpa cc_UC,0x0af002
0aedfc  LAB_0aedfc: addb RL7,#0x1
0aedfe  cmpb RL7,#0x4
0aee00  jmpr cc_C,0x0aed7e
0aee02  jmpa cc_UC,0x0af002
0aee06  LAB_0aee06: mov r4,[r0]
0aee08  cmp r4,#0x79
0aee0c  jmpr cc_NE,0x0aee14
0aee0e  mov r9,0xcb00
0aee12  jmpr cc_UC,0x0aee26
0aee14  LAB_0aee14: mov r4,[r0]
0aee16  cmp r4,#0x7a
0aee1a  jmpr cc_NE,0x0aee22
0aee1c  mov r9,0xcb02
0aee20  jmpr cc_UC,0x0aee26
0aee22  LAB_0aee22: mov r9,0xcb04
0aee26  LAB_0aee26: movb RL4,[r0+#0x16]
0aee2a  cmpb RL4,#0x1
0aee2c  jmpa cc_NE,0x0aef20
0aee30  movb RL5,[r0+#0x18]
0aee34  cmpb RL5,#0x0
0aee36  jmpr cc_EQ,0x0aee40
0aee38  cmpb RL5,#0x1
0aee3a  jmpr cc_EQ,0x0aeeb0
0aee3c  jmpa cc_UC,0x0af002
0aee40  LAB_0aee40: mov r4,#0x1000
0aee44  and r4,r9
0aee46  cmp r4,#0x0
0aee48  jmpr cc_EQ,0x0aee62
0aee4a  mov r4,[r0+#0x14]
0aee4e  cmp r4,0xd18
0aee52  jmpr cc_NE,0x0aee62
0aee54  mov r8,#0x1
0aee56  mov r5,0xd24
0aee5a  mov 0xf68e,r5
0aee5e  jmpa cc_UC,0x0af002
0aee62  LAB_0aee62: mov r4,#0x2000
0aee66  and r4,r9
0aee68  cmp r4,#0x0
0aee6a  jmpr cc_EQ,0x0aee84
0aee6c  mov r4,[r0+#0x14]
0aee70  cmp r4,0xd16
0aee74  jmpr cc_NE,0x0aee84
0aee76  mov r8,#0x1
0aee78  mov r5,0xd22
0aee7c  mov 0xf68e,r5
0aee80  jmpa cc_UC,0x0af002
0aee84  LAB_0aee84: movb RL6,#0x0
0aee86  LAB_0aee86: movbz r4,RL6
0aee88  mov r5,#0x1
0aee8a  shl r5,r4
0aee8c  and r5,r9
0aee8e  cmp r5,#0x0
0aee90  jmpr cc_EQ,0x0aef16
0aee92  movbz r1,RL6
0aee94  shl r1,#0x1
0aee96  mov r4,[r1+#0xd0e]
0aee9a  mov r5,[r0+#0x14]
0aee9e  cmp r5,r4
0aeea0  jmpr cc_NE,0x0aef16
0aeea2  mov r8,#0x1
0aeea4  mov r4,[r1+#0xd1a]
0aeea8  mov 0xf68e,r4
0aeeac  jmpa cc_UC,0x0af002
0aeeb0  LAB_0aeeb0: mov r4,#0x1000
0aeeb4  and r4,r9
0aeeb6  cmp r4,#0x0
0aeeb8  jmpr cc_EQ,0x0aeecc
0aeeba  mov r4,0xd18
0aeebe  mov 0xf68e,r4
0aeec2  mov [-r0],r4
0aeec4  calls 0x0aeba0
0aeec8  add r0,#0x2
0aeeca  mov r8,r4
0aeecc  LAB_0aeecc: mov r4,#0x2000
0aeed0  and r4,r9
0aeed2  cmp r4,#0x0
0aeed4  jmpr cc_EQ,0x0aeee8
0aeed6  mov r4,0xd16
0aeeda  mov 0xf68e,r4
0aeede  mov [-r0],r4
0aeee0  calls 0x0aeba0
0aeee4  add r0,#0x2
0aeee6  mov r8,r4
0aeee8  LAB_0aeee8: movb RL6,#0x0
0aeeea  LAB_0aeeea: movbz r4,RL6
0aeeec  mov r5,#0x1
0aeeee  shl r5,r4
0aeef0  and r5,r9
0aeef2  cmp r5,#0x0
0aeef4  jmpr cc_EQ,0x0aef0c
0aeef6  movbz r4,RL6
0aeef8  shl r4,#0x1
0aeefa  mov r5,[r4+#0xd0e]
0aeefe  mov 0xf68e,r5
0aef02  mov [-r0],r5
0aef04  calls 0x0aeba0
0aef08  add r0,#0x2
0aef0a  mov r8,r4
0aef0c  LAB_0aef0c: addb RL6,#0x1
0aef0e  cmpb RL6,#0x4
0aef10  jmpr cc_C,0x0aeeea
0aef12  jmpa cc_UC,0x0af002
0aef16  LAB_0aef16: addb RL6,#0x1
0aef18  cmpb RL6,#0x4
0aef1a  jmpr cc_C,0x0aee86
0aef1c  jmpa cc_UC,0x0af002
0aef20  LAB_0aef20: movb RL4,[r0+#0x18]
0aef24  cmpb RL4,#0x0
0aef26  jmpr cc_EQ,0x0aef2e
0aef28  cmpb RL4,#0x1
0aef2a  jmpr cc_EQ,0x0aef98
0aef2c  jmpr cc_UC,0x0af002
0aef2e  LAB_0aef2e: mov r4,#0x1000
0aef32  and r4,r9
0aef34  cmp r4,#0x0
0aef36  jmpr cc_EQ,0x0aef4e
0aef38  mov r4,[r0+#0x14]
0aef3c  cmp r4,0xd24
0aef40  jmpr cc_NE,0x0aef4e
0aef42  mov r8,#0x1
0aef44  mov r5,0xd18
0aef48  mov 0xf68e,r5
0aef4c  jmpr cc_UC,0x0af002
0aef4e  LAB_0aef4e: mov r4,#0x2000
0aef52  and r4,r9
0aef54  cmp r4,#0x0
0aef56  jmpr cc_EQ,0x0aef6e
0aef58  mov r4,[r0+#0x14]
0aef5c  cmp r4,0xd22
0aef60  jmpr cc_NE,0x0aef6e
0aef62  mov r8,#0x1
0aef64  mov r5,0xd16
0aef68  mov 0xf68e,r5
0aef6c  jmpr cc_UC,0x0af002
0aef6e  LAB_0aef6e: movb RL6,#0x0
0aef70  LAB_0aef70: movbz r4,RL6
0aef72  mov r5,#0x1
0aef74  shl r5,r4
0aef76  and r5,r9
0aef78  cmp r5,#0x0
0aef7a  jmpr cc_EQ,0x0aeffc
0aef7c  movbz r1,RL6
0aef7e  shl r1,#0x1
0aef80  mov r4,[r1+#0xd1a]
0aef84  mov r5,[r0+#0x14]
0aef88  cmp r5,r4
0aef8a  jmpr cc_NE,0x0aeffc
0aef8c  mov r8,#0x1
0aef8e  mov r4,[r1+#0xd0e]
0aef92  mov 0xf68e,r4
0aef96  jmpr cc_UC,0x0af002
0aef98  LAB_0aef98: mov r4,#0x1000
0aef9c  and r4,r9
0aef9e  cmp r4,#0x0
0aefa0  jmpr cc_EQ,0x0aefb4
0aefa2  mov r4,0xd24
0aefa6  mov 0xf68e,r4
0aefaa  mov [-r0],r4
0aefac  calls 0x0aeba0
0aefb0  add r0,#0x2
0aefb2  mov r8,r4
0aefb4  LAB_0aefb4: mov r4,#0x2000
0aefb8  and r4,r9
0aefba  cmp r4,#0x0
0aefbc  jmpr cc_EQ,0x0aefd0
0aefbe  mov r4,0xd22
0aefc2  mov 0xf68e,r4
0aefc6  mov [-r0],r4
0aefc8  calls 0x0aeba0
0aefcc  add r0,#0x2
0aefce  mov r8,r4
0aefd0  LAB_0aefd0: movb RL6,#0x0
0aefd2  LAB_0aefd2: movbz r4,RL6
0aefd4  mov r5,#0x1
0aefd6  shl r5,r4
0aefd8  and r5,r9
0aefda  cmp r5,#0x0
0aefdc  jmpr cc_EQ,0x0aeff4
0aefde  movbz r4,RL6
0aefe0  shl r4,#0x1
0aefe2  mov r5,[r4+#0xd1a]
0aefe6  mov 0xf68e,r5
0aefea  mov [-r0],r5
0aefec  calls 0x0aeba0
0aeff0  add r0,#0x2
0aeff2  mov r8,r4
0aeff4  LAB_0aeff4: addb RL6,#0x1
0aeff6  cmpb RL6,#0x4
0aeff8  jmpr cc_C,0x0aefd2
0aeffa  jmpr cc_UC,0x0af002
0aeffc  LAB_0aeffc: addb RL6,#0x1
0aeffe  cmpb RL6,#0x4
0af000  jmpr cc_C,0x0aef70
0af002  LAB_0af002: mov r4,r8
0af004  add r0,#0xa
0af008  mov r6,[r0+]
0af00a  mov r7,[r0+]
0af00c  mov r8,[r0+]
0af00e  mov r9,[r0+]
0af010  add r0,#0x8
0af014  rets
*/
