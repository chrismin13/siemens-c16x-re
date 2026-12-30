// obd_ff_precap_special @ 0b0b2e  (206 bytes)

/* Pre-captures freeze frame into staging buffer 0xC796..C7B4 if fault_id matches 0x92844 (0 =
   unused in 7M51BBC) [unused] */

void obd_ff_precap_special(short param_1)

{
  bool bVar1;
  ushort uVar2;
  ushort uVar3;
  bool bVar4;
  byte local_c;
  
  bVar1 = false;
  bVar4 = false;
  while ((!bVar1 && (!bVar4))) {
    if (param_1 == DAT_092844) {
      obd_ff_prep_runtime(param_1);
      uVar3 = 0;
      uVar2 = 0xc79a;
      do {
        *(undefined1 *)((uint3)(uVar2 & 0x3fff) + 0xf0000) =
             *(undefined1 *)((uint3)(*(ushort *)((uint3)(uVar3 << 1) + 0x9280e) & 0x3fff) + 0xf0000)
        ;
        uVar3 = uVar3 + 1;
        uVar2 = uVar2 + 1;
      } while (uVar3 < 9);
      uVar3 = 0;
      uVar2 = 0xc7a3;
      do {
        *(undefined1 *)((uint3)(uVar2 & 0x3fff) + 0xf0000) =
             *(undefined1 *)((uint3)(*(ushort *)((uint3)(uVar3 << 1) + 0x92820) & 0x3fff) + 0xf0000)
        ;
        uVar3 = uVar3 + 1;
        uVar2 = uVar2 + 1;
      } while (uVar3 < 0x12);
      uVar3 = 0;
      uVar2 = 0xc796;
      do {
        local_c = *(byte *)((uint3)(*(short *)((uint3)(ushort)(param_1 * 10) + 0x9231a) + 0xc +
                                    uVar3 & 0x3fff) + 0xf0000);
        if (0x57 < local_c) {
          local_c = 0;
        }
        *(undefined1 *)((uint3)(uVar2 & 0x3fff) + 0xf0000) =
             *(undefined1 *)
              ((uint3)(*(ushort *)((uint3)((ushort)local_c * 6) + 0x9285a) & 0x3fff) + 0xf0000);
        uVar3 = uVar3 + 1;
        uVar2 = uVar2 + 1;
      } while (uVar3 < 4);
      bVar4 = true;
    }
    else {
      bVar1 = true;
    }
  }
  return;
}


/* ---- disassembly ----
0b0b2e  mov [-r0],r12
0b0b30  mov [-r0],r9
0b0b32  mov [-r0],r8
0b0b34  mov [-r0],r7
0b0b36  mov [-r0],r6
0b0b38  sub r0,#0x2
0b0b3a  movb RL6,#0x0
0b0b3c  bclr r9.0x0
0b0b3e  jmpr cc_UC,0x0b0be6
0b0b40  LAB_0b0b40: movbz r4,RL6
0b0b42  shl r4,#0x1
0b0b44  mov r5,[r4+#0x6844]
0b0b48  mov r4,[r0+#0xa]
0b0b4c  cmp r4,r5
0b0b4e  jmpr cc_NE,0x0b0be4
0b0b50  mov r12,r4
0b0b52  calls 0x0b11b0
0b0b56  mov r7,#0xc79a
0b0b5a  movbz r1,RL6
0b0b5c  shl r1,#0x5
0b0b5e  add r7,r1
0b0b60  mov r8,#0x0
0b0b62  LAB_0b0b62: mov r4,r8
0b0b64  shl r4,#0x1
0b0b66  mov r5,[r4+#0x680e]
0b0b6a  mov r4,r7
0b0b6c  add r7,#0x1
0b0b6e  movb [r4],[r5]
0b0b70  add r8,#0x1
0b0b72  cmp r8,#0x9
0b0b76  jmpr cc_C,0x0b0b62
0b0b78  mov r7,#0xc7a3
0b0b7c  add r7,r1
0b0b7e  mov r8,#0x0
0b0b80  LAB_0b0b80: mov r4,r8
0b0b82  shl r4,#0x1
0b0b84  mov r5,[r4+#0x6820]
0b0b88  mov r4,r7
0b0b8a  add r7,#0x1
0b0b8c  movb [r4],[r5]
0b0b8e  add r8,#0x1
0b0b90  cmp r8,#0x12
0b0b94  jmpr cc_C,0x0b0b80
0b0b96  mov r7,#0xc796
0b0b9a  add r7,r1
0b0b9c  mov r8,#0x0
0b0b9e  LAB_0b0b9e: mov r4,[r0+#0xa]
0b0ba2  mov r5,r4
0b0ba4  shl r5,#0x2
0b0ba6  add r5,r4
0b0ba8  shl r5,#0x1
0b0baa  mov r2,[r5+#0x631a]
0b0bae  add r2,#0xc
0b0bb2  add r2,r8
0b0bb4  movb [r0],[r2]
0b0bb6  movb RL4,[r0]
0b0bb8  cmpb RL4,#0x58
0b0bbc  jmpr cc_C,0x0b0bc2
0b0bbe  movb RL5,#0x0
0b0bc0  movb [r0],RL5
0b0bc2  LAB_0b0bc2: movb RL4,[r0]
0b0bc4  movbz r4,RL4
0b0bc6  mov r5,r4
0b0bc8  shl r5,#0x2
0b0bca  sub r5,r4
0b0bcc  shl r5,#0x1
0b0bce  mov r4,[r5+#0x685a]
0b0bd2  movb RL5,[r4]
0b0bd4  mov r4,r7
0b0bd6  add r7,#0x1
0b0bd8  movb [r4],RL5
0b0bda  add r8,#0x1
0b0bdc  cmp r8,#0x4
0b0bde  jmpr cc_C,0x0b0b9e
0b0be0  bset r9.0x0
0b0be2  jmpr cc_UC,0x0b0be6
0b0be4  LAB_0b0be4: addb RL6,#0x1
0b0be6  LAB_0b0be6: cmpb RL6,#0x1
0b0be8  jmpr cc_NC,0x0b0bee
0b0bea  jnb r9.0x0,0x0b0b40
0b0bee  LAB_0b0bee: add r0,#0x2
0b0bf0  mov r6,[r0+]
0b0bf2  mov r7,[r0+]
0b0bf4  mov r8,[r0+]
0b0bf6  mov r9,[r0+]
0b0bf8  add r0,#0x2
0b0bfa  rets
*/
