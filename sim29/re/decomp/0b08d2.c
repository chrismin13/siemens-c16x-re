// obd_ff_capture_slot @ 0b08d2  (604 bytes)

/* Allocates free 32 B freeze-frame buffer in 0xC656 (marked by byte 0 == 0xFF) & captures 18 B OBD
   PIDs (0x92820), 9 B snapshot (0x9280E) & 4 B fault env (0x9285A via cal_rec[+12..15]); returns
   ff_idx */

ushort obd_ff_capture_slot(ushort param_1)

{
  short sVar1;
  short sVar2;
  ushort uVar3;
  bool bVar4;
  bool bVar5;
  ushort uVar6;
  ushort uVar7;
  byte local_14;
  byte local_13;
  ushort local_12;
  byte local_e;
  
  uVar6 = 0;
  sVar2 = (param_1 & 0xff) * 10;
  sVar1 = *(short *)((uint3)(sVar2 + 0xc3ecU & 0x3fff) + 0xf0000);
  local_14 = *(byte *)((uint3)(sVar2 + 0xc3f0U & 0x3fff) + 0xf0000);
  local_13 = 0;
  bVar4 = false;
  while ((local_13 == 0 && (!bVar4))) {
    if (sVar1 == DAT_092844) {
      bVar4 = true;
    }
    else {
      local_13 = 1;
    }
  }
  if (local_14 == 1) {
    uVar7 = 0;
    bVar5 = false;
    while ((uVar7 < 10 && (!bVar5))) {
      if ((&v_obd_ff_bufs)[uVar7 << 5] != -1) {
        bVar5 = true;
        uVar6 = uVar7;
      }
      uVar7 = uVar7 + 1;
    }
  }
  else {
    uVar6 = (ushort)*(byte *)((uint3)(sVar2 + 0xc3f3U & 0x3fff) + 0xf0000);
  }
  if (bVar4) {
    sVar1 = (uVar6 & 0xff) * 0x20;
    if ((local_14 == 1) || ((*(ushort *)((uint3)(sVar2 + 0xc3eeU & 0x3fff) + 0xf0000) & 0x100) != 0)
       ) {
      lib_memcpy_near(sVar1 + -0x399c,(ushort)local_13 * 0x20 + -0x385d,0x12,param_1);
      *(undefined1 *)((uint3)(sVar1 + 0xc656U & 0x3fff) + 0xf0000) = 0xff;
    }
    if ((local_14 == 1) || ((*(ushort *)((uint3)(sVar2 + 0xc3eeU & 0x3fff) + 0xf0000) & 0x100) != 0)
       ) {
      lib_memcpy_near(sVar1 + -0x39a5,(ushort)local_13 * 0x20 + -0x3866,9,param_1);
    }
    if (local_14 < 2) {
      local_14 = local_14 - 1;
    }
    else {
      local_14 = 0;
    }
    lib_memcpy_near(sVar1 + -0x39a9 + (ushort)local_14 * 4,(ushort)local_13 * 0x20 + -0x386a,4,
                    param_1);
  }
  else {
    obd_ff_prep_runtime(sVar1);
    if ((local_14 == 1) || ((*(ushort *)((uint3)(sVar2 + 0xc3eeU & 0x3fff) + 0xf0000) & 0x100) != 0)
       ) {
      uVar3 = (uVar6 & 0xff) * 0x20;
      (&v_obd_ff_bufs)[uVar3] = 0xff;
      uVar7 = 0;
      local_12 = uVar3 + 0xc664;
      do {
        *(undefined1 *)((uint3)(local_12 & 0x3fff) + 0xf0000) =
             *(undefined1 *)((uint3)(*(ushort *)((uint3)(uVar7 << 1) + 0x92820) & 0x3fff) + 0xf0000)
        ;
        uVar7 = uVar7 + 1;
        local_12 = local_12 + 1;
      } while (uVar7 < 0x12);
    }
    if ((local_14 == 1) || ((*(ushort *)((uint3)(sVar2 + 0xc3eeU & 0x3fff) + 0xf0000) & 0x100) != 0)
       ) {
      uVar7 = 0;
      local_12 = (uVar6 & 0xff) * 0x20 + 0xc65b;
      do {
        *(undefined1 *)((uint3)(local_12 & 0x3fff) + 0xf0000) =
             *(undefined1 *)((uint3)(*(ushort *)((uint3)(uVar7 << 1) + 0x9280e) & 0x3fff) + 0xf0000)
        ;
        uVar7 = uVar7 + 1;
        local_12 = local_12 + 1;
      } while (uVar7 < 9);
    }
    if (local_14 < 2) {
      local_14 = local_14 - 1;
    }
    else {
      local_14 = 0;
    }
    uVar7 = 0;
    local_12 = (ushort)local_14 * 4 + (uVar6 & 0xff) * 0x20 + 0xc657;
    do {
      local_e = *(byte *)((uint3)(*(short *)((uint3)(ushort)(sVar1 * 10) + 0x9231a) + 0xc + uVar7 &
                                 0x3fff) + 0xf0000);
      if (0x57 < local_e) {
        local_e = 0;
      }
      *(undefined1 *)((uint3)(local_12 & 0x3fff) + 0xf0000) =
           *(undefined1 *)
            ((uint3)(*(ushort *)((uint3)((ushort)local_e * 6) + 0x9285a) & 0x3fff) + 0xf0000);
      uVar7 = uVar7 + 1;
      local_12 = local_12 + 1;
    } while (uVar7 < 4);
  }
  return uVar6 & 0xff;
}


/* ---- disassembly ----
0b08d2  mov [-r0],r12
0b08d4  mov [-r0],r9
0b08d6  mov [-r0],r8
0b08d8  mov [-r0],r7
0b08da  mov [-r0],r6
0b08dc  sub r0,#0xc
0b08e0  movb RL7,#0x0
0b08e2  mov r4,#0xc3ea
0b08e6  mov r5,r12
0b08e8  movbz r5,RL5
0b08ea  mov r2,r5
0b08ec  shl r2,#0x2
0b08ee  add r2,r5
0b08f0  shl r2,#0x1
0b08f2  add r4,r2
0b08f4  mov [r0],r4
0b08f6  mov r5,[r4+#0x2]
0b08fa  mov [r0+#0xa],r5
0b08fe  movb RL6,[r4+#0x6]
0b0902  movb RL4,#0x0
0b0904  movb [r0+#0x3],RL4
0b0908  bclr r9.0x1
0b090a  jmpr cc_UC,0x0b092e
0b090c  LAB_0b090c: movb RL4,[r0+#0x3]
0b0910  movbz r4,RL4
0b0912  shl r4,#0x1
0b0914  mov r5,[r4+#0x6844]
0b0918  mov r4,[r0+#0xa]
0b091c  cmp r4,r5
0b091e  jmpr cc_NE,0x0b0924
0b0920  bset r9.0x1
0b0922  jmpr cc_UC,0x0b092e
0b0924  LAB_0b0924: movb RL4,[r0+#0x3]
0b0928  addb RL4,#0x1
0b092a  movb [r0+#0x3],RL4
0b092e  LAB_0b092e: movb RL4,[r0+#0x3]
0b0932  cmpb RL4,#0x1
0b0934  jmpr cc_NC,0x0b093a
0b0936  jnb r9.0x1,0x0b090c
0b093a  LAB_0b093a: cmpb RL6,#0x1
0b093c  jmpr cc_NE,0x0b0964
0b093e  mov r8,#0x0
0b0940  bclr r9.0x0
0b0942  jmpr cc_UC,0x0b0958
0b0944  LAB_0b0944: mov r4,r8
0b0946  shl r4,#0x5
0b0948  movb RL5,[r4+#0xc656]
0b094c  cmpb RL5,#0xff
0b0950  jmpr cc_EQ,0x0b0956
0b0952  mov r7,r8
0b0954  bset r9.0x0
0b0956  LAB_0b0956: add r8,#0x1
0b0958  LAB_0b0958: cmp r8,#0xa
0b095c  jmpr cc_NC,0x0b096a
0b095e  jnb r9.0x0,0x0b0944
0b0962  jmpr cc_UC,0x0b096a
0b0964  LAB_0b0964: mov r4,[r0]
0b0966  movb RL7,[r4+#0x9]
0b096a  LAB_0b096a: jnb r9.0x1,0x0b0a16
0b096e  mov r4,#0xc656
0b0972  movbz r5,RL7
0b0974  shl r5,#0x5
0b0976  add r4,r5
0b0978  mov [r0+#0x6],r4
0b097c  cmpb RL6,#0x1
0b097e  jmpr cc_EQ,0x0b098a
0b0980  mov r5,[r0]
0b0982  mov r2,[r5+#0x4]
0b0986  jnb r2.0x8,0x0b09b2
0b098a  LAB_0b098a: mov r12,[r0+#0x6]
0b098e  add r12,#0xe
0b0992  mov r13,#0xc7a3
0b0996  movb RL4,[r0+#0x3]
0b099a  movbz r4,RL4
0b099c  shl r4,#0x5
0b099e  add r13,r4
0b09a0  mov r14,#0x12
0b09a4  calls 0x0df442
0b09a8  movb RL4,#0xff
0b09ac  mov r5,[r0+#0x6]
0b09b0  movb [r5],RL4
0b09b2  LAB_0b09b2: cmpb RL6,#0x1
0b09b4  jmpr cc_EQ,0x0b09c0
0b09b6  mov r4,[r0]
0b09b8  mov r5,[r4+#0x4]
0b09bc  jnb r5.0x8,0x0b09da
0b09c0  LAB_0b09c0: mov r12,[r0+#0x6]
0b09c4  add r12,#0x5
0b09c6  mov r13,#0xc79a
0b09ca  movb RL4,[r0+#0x3]
0b09ce  movbz r4,RL4
0b09d0  shl r4,#0x5
0b09d2  add r13,r4
0b09d4  mov r14,#0x9
0b09d6  calls 0x0df442
0b09da  LAB_0b09da: cmpb RL6,#0x1
0b09dc  jmpr cc_UGT,0x0b09e8
0b09de  movb RL4,RL6
0b09e0  subb RL4,#0x1
0b09e2  movb [r0+#0x2],RL4
0b09e6  jmpr cc_UC,0x0b09ee
0b09e8  LAB_0b09e8: movb RL4,#0x0
0b09ea  movb [r0+#0x2],RL4
0b09ee  LAB_0b09ee: mov r12,[r0+#0x6]
0b09f2  add r12,#0x1
0b09f4  movb RL4,[r0+#0x2]
0b09f8  movbz r4,RL4
0b09fa  shl r4,#0x2
0b09fc  add r12,r4
0b09fe  mov r13,#0xc796
0b0a02  movb RL4,[r0+#0x3]
0b0a06  movbz r4,RL4
0b0a08  shl r4,#0x5
0b0a0a  add r13,r4
0b0a0c  mov r14,#0x4
0b0a0e  calls 0x0df442
0b0a12  jmpa cc_UC,0x0b0b1c
0b0a16  LAB_0b0a16: mov r12,[r0+#0xa]
0b0a1a  calls 0x0b11b0
0b0a1e  cmpb RL6,#0x1
0b0a20  jmpr cc_EQ,0x0b0a2c
0b0a22  mov r4,[r0]
0b0a24  mov r5,[r4+#0x4]
0b0a28  jnb r5.0x8,0x0b0a62
0b0a2c  LAB_0b0a2c: movb RL4,#0xff
0b0a30  movbz r1,RL7
0b0a32  shl r1,#0x5
0b0a34  movb [r1+#0xc656],RL4
0b0a38  mov r4,#0xc664
0b0a3c  add r4,r1
0b0a3e  mov [r0+#0x4],r4
0b0a42  mov r8,#0x0
0b0a44  LAB_0b0a44: mov r4,r8
0b0a46  shl r4,#0x1
0b0a48  mov r5,[r4+#0x6820]
0b0a4c  mov r4,[r0+#0x4]
0b0a50  add r4,#0x1
0b0a52  mov [r0+#0x4],r4
0b0a56  sub r4,#0x1
0b0a58  movb [r4],[r5]
0b0a5a  add r8,#0x1
0b0a5c  cmp r8,#0x12
0b0a60  jmpr cc_C,0x0b0a44
0b0a62  LAB_0b0a62: cmpb RL6,#0x1
0b0a64  jmpr cc_EQ,0x0b0a70
0b0a66  mov r4,[r0]
0b0a68  mov r5,[r4+#0x4]
0b0a6c  jnb r5.0x8,0x0b0a9e
0b0a70  LAB_0b0a70: mov r4,#0xc65b
0b0a74  movbz r5,RL7
0b0a76  shl r5,#0x5
0b0a78  add r4,r5
0b0a7a  mov [r0+#0x4],r4
0b0a7e  mov r8,#0x0
0b0a80  LAB_0b0a80: mov r4,r8
0b0a82  shl r4,#0x1
0b0a84  mov r5,[r4+#0x680e]
0b0a88  mov r4,[r0+#0x4]
0b0a8c  add r4,#0x1
0b0a8e  mov [r0+#0x4],r4
0b0a92  sub r4,#0x1
0b0a94  movb [r4],[r5]
0b0a96  add r8,#0x1
0b0a98  cmp r8,#0x9
0b0a9c  jmpr cc_C,0x0b0a80
0b0a9e  LAB_0b0a9e: cmpb RL6,#0x1
0b0aa0  jmpr cc_UGT,0x0b0aac
0b0aa2  movb RL4,RL6
0b0aa4  subb RL4,#0x1
0b0aa6  movb [r0+#0x2],RL4
0b0aaa  jmpr cc_UC,0x0b0ab2
0b0aac  LAB_0b0aac: movb RL4,#0x0
0b0aae  movb [r0+#0x2],RL4
0b0ab2  LAB_0b0ab2: movb RL4,[r0+#0x2]
0b0ab6  movbz r4,RL4
0b0ab8  shl r4,#0x2
0b0aba  movbz r5,RL7
0b0abc  shl r5,#0x5
0b0abe  add r4,r5
0b0ac0  mov r5,#0xc657
0b0ac4  add r5,r4
0b0ac6  mov [r0+#0x4],r5
0b0aca  mov r8,#0x0
0b0acc  LAB_0b0acc: mov r4,[r0+#0xa]
0b0ad0  mov r5,r4
0b0ad2  shl r5,#0x2
0b0ad4  add r5,r4
0b0ad6  shl r5,#0x1
0b0ad8  mov r2,[r5+#0x631a]
0b0adc  add r2,#0xc
0b0ae0  add r2,r8
0b0ae2  movb RL4,[r2]
0b0ae4  movb [r0+#0x8],RL4
0b0ae8  cmpb RL4,#0x58
0b0aec  jmpr cc_C,0x0b0af4
0b0aee  movb RL5,#0x0
0b0af0  movb [r0+#0x8],RL5
0b0af4  LAB_0b0af4: movb RL4,[r0+#0x8]
0b0af8  movbz r4,RL4
0b0afa  mov r5,r4
0b0afc  shl r5,#0x2
0b0afe  sub r5,r4
0b0b00  shl r5,#0x1
0b0b02  mov r4,[r5+#0x685a]
0b0b06  movb RL5,[r4]
0b0b08  mov r4,[r0+#0x4]
0b0b0c  add r4,#0x1
0b0b0e  mov [r0+#0x4],r4
0b0b12  sub r4,#0x1
0b0b14  movb [r4],RL5
0b0b16  add r8,#0x1
0b0b18  cmp r8,#0x4
0b0b1a  jmpr cc_C,0x0b0acc
0b0b1c  LAB_0b0b1c: movb RL4,RL7
0b0b1e  add r0,#0xc
0b0b22  mov r6,[r0+]
0b0b24  mov r7,[r0+]
0b0b26  mov r8,[r0+]
0b0b28  mov r9,[r0+]
0b0b2a  add r0,#0x2
0b0b2c  rets
*/
