// obd_dc_end_heal_slots @ 0b0000  (480 bytes)

/* Driving-cycle end (called by 0b036a): decrements 40-warmup-cycle aging counter (+7) & MIL healing
   counter (+8) via 0xF0CD0, deletes aged-out slots via 0b05a4 */

void obd_dc_end_heal_slots(void)

{
  ushort uVar1;
  ushort uVar2;
  short sVar3;
  short sVar4;
  byte bVar5;
  ushort uVar6;
  char cVar7;
  byte bVar8;
  ushort uVar9;
  ushort local_e;
  
  bVar8 = 0;
  while (bVar5 = v_obd_dtc_slot_cnt, bVar8 < bVar5) {
    sVar4 = (ushort)bVar8 * 10;
    uVar9 = (ushort)*(byte *)((uint3)(sVar4 + 0xc3f2U & 0x3fff) + 0xf0000);
    cVar7 = *(char *)((uint3)(sVar4 + 0xc3f1U & 0x3fff) + 0xf0000);
    sVar3 = *(short *)((uint3)(sVar4 + 0xc3ecU & 0x3fff) + 0xf0000);
    uVar1 = *(ushort *)((uint3)(sVar4 + 0xc3eeU & 0x3fff) + 0xf0000);
    uVar2 = *(ushort *)
             ((uint3)(*(ushort *)((uint3)(ushort)(sVar3 * 10) + 0x9231c) & 0x3fff) + 0xf0000);
    if ((uVar1 & 0x800) == 0) {
      uVar6 = v_obd_dc_mil_flags;
      if ((uVar6 & 4) != 0) {
        if (c_obd_simcond_en == '\0') {
          if (((uVar9 == 0) || (((uVar1 & 0x80) == 0 && ((uVar2 & 0x20) != 0)))) && (cVar7 != '\0'))
          {
            cVar7 = cVar7 + -1;
          }
        }
        else if (uVar9 == 0) {
          if (cVar7 != '\0') {
            cVar7 = cVar7 + -1;
          }
        }
        else if (((uVar1 & 0x80) == 0) && ((uVar2 & 0x20) != 0)) {
          obd_simcond_heal_chk(sVar3);
          uVar6 = PSW;
          if (((uVar6 & 0x40) != 0) && (cVar7 != '\0')) {
            cVar7 = cVar7 + -1;
          }
        }
      }
      local_e = uVar1;
      if ((uVar2 & 0x20) != 0) {
        if (c_obd_simcond_en == '\0') {
          if ((uVar1 & 0x200) == 0) {
            uVar9 = 0;
            local_e = uVar1 & 0xfedf | 0x100;
          }
          else {
            local_e = uVar1 & 0xffdf;
            if ((uVar1 & 0x80) == 0) {
              uVar9 = 0;
            }
            else {
              uVar9 = uVar9 - *(byte *)((uint3)(ushort)(((short)(*(byte *)((uint3)(*(short *)((uint3
                                                  )(ushort)(sVar3 * 10) + 0x9231a) + 0x10U & 0x3fff)
                                                  + 0xf0000) & 0xf0) >> 4) << 2) + 0xf0cd0);
              if ((short)uVar9 < 1) {
                uVar9 = 0;
                local_e = uVar1 & 0xff5f;
              }
            }
          }
        }
        else {
          obd_simcond_heal_chk(sVar3);
          uVar2 = PSW;
          if ((uVar2 & 0x40) != 0) {
            if ((uVar1 & 0x200) == 0) {
              uVar9 = 0;
              local_e = uVar1 & 0xfedf | 0x100;
            }
            else {
              local_e = uVar1 & 0xffdf;
              if ((uVar1 & 0x80) == 0) {
                uVar9 = 0;
              }
              else {
                uVar9 = uVar9 - *(byte *)((uint3)(ushort)(((short)(*(byte *)((uint3)(*(short *)((
                                                  uint3)(ushort)(sVar3 * 10) + 0x9231a) + 0x10U &
                                                  0x3fff) + 0xf0000) & 0xf0) >> 4) << 2) + 0xf0cd0);
                if ((short)uVar9 < 1) {
                  uVar9 = 0;
                  local_e = uVar1 & 0xff5f;
                }
              }
            }
          }
        }
      }
      if (((local_e & 0x200) != 0) || ((local_e & 0x100) != 0)) {
        local_e = local_e & 0xfbff;
      }
      *(ushort *)((uint3)(sVar4 + 0xc3eeU & 0x3fff) + 0xf0000) = local_e;
      *(char *)((uint3)(sVar4 + 0xc3f2U & 0x3fff) + 0xf0000) = (char)uVar9;
      *(char *)((uint3)(sVar4 + 0xc3f1U & 0x3fff) + 0xf0000) = cVar7;
    }
    else {
      uVar1 = (ushort)bVar8 * 10 + 0xc3ee;
      *(ushort *)((uint3)(uVar1 & 0x3fff) + 0xf0000) =
           *(ushort *)((uint3)(uVar1 & 0x3fff) + 0xf0000) & 0xf7ff;
    }
    if ((cVar7 == '\0') && (uVar9 == 0)) {
      obd_slot_delete_compact(bVar8);
    }
    else {
      bVar8 = bVar8 + 1;
    }
  }
  return;
}


/* ---- disassembly ----
0b0000  mov [-r0],r9
0b0002  mov [-r0],r8
0b0004  mov [-r0],r7
0b0006  mov [-r0],r6
0b0008  sub r0,#0x6
0b000a  movb RL7,#0x0
0b000c  jmpa cc_UC,0x0b01cc
0b0010  LAB_0b0010: mov r8,#0xc3ea
0b0014  movbz r4,RL7
0b0016  mov r5,r4
0b0018  shl r5,#0x2
0b001a  add r5,r4
0b001c  shl r5,#0x1
0b001e  add r8,r5
0b0020  mov r4,r8
0b0022  add r4,#0x8
0b0026  movb RL5,[r4]
0b0028  movbz r9,RL5
0b002a  mov r4,r8
0b002c  add r4,#0x7
0b002e  movb RL6,[r4]
0b0030  mov r4,[r8+#0x2]
0b0034  mov [r0+#0x4],r4
0b0038  mov r5,r8
0b003a  add r5,#0x4
0b003c  mov [r0],[r5]
0b003e  mov r2,r4
0b0040  shl r2,#0x2
0b0042  add r2,r4
0b0044  shl r2,#0x1
0b0046  mov r3,[r2+#0x631c]
0b004a  mov r2,[r3]
0b004c  mov [r0+#0x2],r2
0b0050  mov r3,[r0]
0b0052  jnb r3.0xb,0x0b005a
0b0056  jmpa cc_UC,0x0b01a2
0b005a  LAB_0b005a: jnb 0xfd36.0x2,0x0b00ae
0b005e  movb RL4,0x225a
0b0062  cmpb RL4,#0x0
0b0064  jmpr cc_EQ,0x0b0092
0b0066  cmp r9,#0x0
0b0068  jmpr cc_NE,0x0b0070
0b006a  cmpb RL6,#0x0
0b006c  jmpr cc_ULE,0x0b00ae
0b006e  jmpr cc_UC,0x0b00ac
0b0070  LAB_0b0070: mov r4,[r0]
0b0072  jb r4.0x7,0x0b00ae
0b0076  mov r5,[r0+#0x2]
0b007a  jnb r5.0x5,0x0b00ae
0b007e  mov r12,[r0+#0x4]
0b0082  calls 0x0b1d70
0b0086  jnb 0xff10.0x6,0x0b00ae
0b008a  cmpb RL6,#0x0
0b008c  jmpr cc_ULE,0x0b00ae
0b008e  subb RL6,#0x1
0b0090  jmpr cc_UC,0x0b00ae
0b0092  LAB_0b0092: cmp r9,#0x0
0b0094  jmpr cc_EQ,0x0b00a4
0b0096  mov r4,[r0]
0b0098  jb r4.0x7,0x0b00ae
0b009c  mov r5,[r0+#0x2]
0b00a0  jnb r5.0x5,0x0b00ae
0b00a4  LAB_0b00a4: cmpb RL6,#0x0
0b00a6  jmpr cc_ULE,0x0b00ae
0b00a8  subb RL6,#0x1
0b00aa  jmpr cc_UC,0x0b00ae
0b00ac  LAB_0b00ac: subb RL6,#0x1
0b00ae  LAB_0b00ae: mov r4,[r0+#0x2]
0b00b2  jnb r4.0x5,0x0b017c
0b00b6  movb RL4,0x225a
0b00ba  cmpb RL4,#0x0
0b00bc  jmpr cc_EQ,0x0b0124
0b00be  mov r12,[r0+#0x4]
0b00c2  calls 0x0b1d70
0b00c6  jnb 0xff10.0x6,0x0b017c
0b00ca  mov r4,[r0]
0b00cc  and r4,#0xffdf
0b00d0  mov [r0],r4
0b00d2  mov r5,[r0]
0b00d4  jnb r5.0x9,0x0b0118
0b00d8  mov r2,[r0]
0b00da  jnb r2.0x7,0x0b0114
0b00de  mov r3,[r0+#0x4]
0b00e2  mov r1,r3
0b00e4  shl r1,#0x2
0b00e6  add r1,r3
0b00e8  shl r1,#0x1
0b00ea  mov r2,[r1+#0x631a]
0b00ee  movb RL4,[r2+#0x10]
0b00f2  movbz r4,RL4
0b00f4  and r4,#0xf0
0b00f8  ashr r4,#0x4
0b00fa  shl r4,#0x2
0b00fc  movb RL5,[r4+#0xcd0]
0b0100  movbz r4,RL5
0b0102  sub r9,r4
0b0104  cmp r9,#0x0
0b0106  jmpr cc_SGT,0x0b017c
0b0108  mov r4,[r0]
0b010a  and r4,#0xff7f
0b010e  mov [r0],r4
0b0110  mov r9,#0x0
0b0112  jmpr cc_UC,0x0b017c
0b0114  LAB_0b0114: mov r9,#0x0
0b0116  jmpr cc_UC,0x0b017c
0b0118  LAB_0b0118: mov r9,#0x0
0b011a  mov r4,[r0]
0b011c  bfldh r4,#0x1,#0x1
0b0120  mov [r0],r4
0b0122  jmpr cc_UC,0x0b017c
0b0124  LAB_0b0124: mov r4,[r0]
0b0126  and r4,#0xffdf
0b012a  mov [r0],r4
0b012c  mov r5,[r0]
0b012e  jnb r5.0x9,0x0b0172
0b0132  mov r2,[r0]
0b0134  jnb r2.0x7,0x0b016e
0b0138  mov r3,[r0+#0x4]
0b013c  mov r1,r3
0b013e  shl r1,#0x2
0b0140  add r1,r3
0b0142  shl r1,#0x1
0b0144  mov r2,[r1+#0x631a]
0b0148  movb RL4,[r2+#0x10]
0b014c  movbz r4,RL4
0b014e  and r4,#0xf0
0b0152  ashr r4,#0x4
0b0154  shl r4,#0x2
0b0156  movb RL5,[r4+#0xcd0]
0b015a  movbz r4,RL5
0b015c  sub r9,r4
0b015e  cmp r9,#0x0
0b0160  jmpr cc_SGT,0x0b017c
0b0162  mov r4,[r0]
0b0164  and r4,#0xff7f
0b0168  mov [r0],r4
0b016a  mov r9,#0x0
0b016c  jmpr cc_UC,0x0b017c
0b016e  LAB_0b016e: mov r9,#0x0
0b0170  jmpr cc_UC,0x0b017c
0b0172  LAB_0b0172: mov r9,#0x0
0b0174  mov r4,[r0]
0b0176  bfldh r4,#0x1,#0x1
0b017a  mov [r0],r4
0b017c  LAB_0b017c: mov r4,[r0]
0b017e  jb r4.0x9,0x0b0188
0b0182  mov r5,[r0]
0b0184  jnb r5.0x8,0x0b0190
0b0188  LAB_0b0188: mov r4,[r0]
0b018a  and r4,#0xfbff
0b018e  mov [r0],r4
0b0190  LAB_0b0190: mov r4,r8
0b0192  add r4,#0x4
0b0194  mov [r4],[r0]
0b0196  mov r4,r9
0b0198  movb [r8+#0x8],RL4
0b019c  movb [r8+#0x7],RL6
0b01a0  jmpr cc_UC,0x0b01ba
0b01a2  LAB_0b01a2: mov r4,#0xc3ee
0b01a6  movbz r5,RL7
0b01a8  mov r2,r5
0b01aa  shl r2,#0x2
0b01ac  add r2,r5
0b01ae  shl r2,#0x1
0b01b0  add r4,r2
0b01b2  mov r5,[r4]
0b01b4  and r5,#0xf7ff
0b01b8  mov [r4],r5
0b01ba  LAB_0b01ba: cmpb RL6,#0x0
0b01bc  jmpr cc_NE,0x0b01ca
0b01be  cmp r9,#0x0
0b01c0  jmpr cc_NE,0x0b01ca
0b01c2  movbz r12,RL7
0b01c4  calls 0x0b05a4
0b01c8  jmpr cc_UC,0x0b01cc
0b01ca  LAB_0b01ca: addb RL7,#0x1
0b01cc  LAB_0b01cc: cmpb RL7,0xc3d0
0b01d0  jmpa cc_C,0x0b0010
0b01d4  add r0,#0x6
0b01d6  mov r6,[r0+]
0b01d8  mov r7,[r0+]
0b01da  mov r8,[r0+]
0b01dc  mov r9,[r0+]
0b01de  rets
*/
