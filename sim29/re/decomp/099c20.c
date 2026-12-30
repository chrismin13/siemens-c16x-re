// nvm_vid_flash_to_ram @ 099c20  (182 bytes)

/* Unpacks Ford VID/adaptation block from flash 0x0FF804+ into ext RAM (ADDRSEL2=0x504, DPP2=0x417)
   using copy table prog_vid_copy_table (0x91C8E, 9 regions = 1814 B) after verifying header
   0x0FF800 == sum == -0x0FF802; restores overlay via 099c12 */

void nvm_vid_flash_to_ram(void)

{
  bool bVar1;
  ushort uVar2;
  ushort uVar3;
  short sVar4;
  ushort local_c;
  ushort local_a;
  
  sVar4 = 0;
  __atomic(3);
  ADDRSEL2 = 0x504;
  DPP2 = 0x417;
  if (DAT_0ff800 != -1) {
    uVar3 = 0x5c8e;
    while (*(short *)((uint3)(uVar3 & 0x3fff) + 0xf0000) != 0) {
      sVar4 = sVar4 + *(short *)((uint3)(uVar3 + 2 & 0x3fff) + 0xf0000);
      uVar3 = uVar3 + 4;
    }
    if (sVar4 == DAT_0ff800) {
      if (-DAT_0ff802 != sVar4) {
        sVar4 = 0;
      }
    }
    else {
      sVar4 = 0;
    }
  }
  if (sVar4 != 0) {
    local_c = (ushort)&DAT_0ff804;
    local_a = 0xf;
    uVar3 = 0x5c8e;
    while (*(short *)((uint3)(uVar3 & 0x3fff) + 0xf0000) != 0) {
      uVar2 = *(ushort *)((uint3)(uVar3 & 0x3fff) + 0xf0000);
      for (sVar4 = *(short *)((uint3)(uVar3 + 2 & 0x3fff) + 0xf0000); sVar4 != 0; sVar4 = sVar4 + -1
          ) {
        *(undefined1 *)((uint3)(uVar2 & 0x3fff) + 0xf0000) =
             *(undefined1 *)((uint3)local_c + (uint3)local_a * 0x10000);
        uVar2 = uVar2 + 1;
        bVar1 = 0xfffe < local_c;
        local_c = local_c + 1;
        local_a = local_a + bVar1;
      }
      uVar3 = uVar3 + 4;
    }
    nvm_vid_overlay_restore();
  }
  return;
}


/* ---- disassembly ----
099c20  mov [-r0],r9
099c22  mov [-r0],r8
099c24  mov [-r0],r7
099c26  mov [-r0],r6
099c28  sub r0,#0x4
099c2a  mov r9,#0x0
099c2c  atomic #0x3
099c2e  mov 0xfe1a,#0x504
099c32  mov 0xfe04,#0x417
099c36  nop
099c38  mov r4,#0xf800
099c3c  mov r5,#0xf
099c3e  exts r5, #0x1
099c40  mov r2,[r4]
099c42  cmp r2,#0xffff
099c46  jmpr cc_EQ,0x099c82
099c48  mov r8,#0x5c8e
099c4c  jmpr cc_UC,0x099c56
099c4e  LAB_099c4e: mov r4,[r8+#0x2]
099c52  add r9,r4
099c54  add r8,#0x4
099c56  LAB_099c56: mov r4,[r8]
099c58  cmp r4,#0x0
099c5a  jmpr cc_NE,0x099c4e
099c5c  mov r4,#0xf800
099c60  mov r5,#0xf
099c62  exts r5, #0x1
099c64  mov r2,[r4]
099c66  cmp r9,r2
099c68  jmpr cc_NE,0x099c80
099c6a  mov r6,r9
099c6c  neg r6
099c6e  mov r4,#0xf802
099c72  mov r5,#0xf
099c74  exts r5, #0x1
099c76  mov r2,[r4]
099c78  cmp r6,r2
099c7a  jmpr cc_EQ,0x099c82
099c7c  mov r9,#0x0
099c7e  jmpr cc_UC,0x099c82
099c80  LAB_099c80: mov r9,#0x0
099c82  LAB_099c82: cmp r9,#0x0
099c84  jmpr cc_EQ,0x099cca
099c86  mov r4,#0xf804
099c8a  mov r5,#0xf
099c8c  mov [r0],r4
099c8e  mov [r0+#0x2],r5
099c92  mov r8,#0x5c8e
099c96  jmpr cc_UC,0x099cc0
099c98  LAB_099c98: mov r7,[r8]
099c9a  mov r9,[r8+#0x2]
099c9e  jmpr cc_UC,0x099cba
099ca0  LAB_099ca0: mov r4,[r0]
099ca2  mov r5,[r0+#0x2]
099ca6  exts r5, #0x1
099ca8  movb RL3,[r4]
099caa  movb [r7],RL3
099cac  add r7,#0x1
099cae  add r4,#0x1
099cb0  addc r5,#0x0
099cb2  mov [r0],r4
099cb4  mov [r0+#0x2],r5
099cb8  sub r9,#0x1
099cba  LAB_099cba: cmp r9,#0x0
099cbc  jmpr cc_NE,0x099ca0
099cbe  add r8,#0x4
099cc0  LAB_099cc0: mov r4,[r8]
099cc2  cmp r4,#0x0
099cc4  jmpr cc_NE,0x099c98
099cc6  calls 0x099c12
099cca  LAB_099cca: add r0,#0x4
099ccc  mov r6,[r0+]
099cce  mov r7,[r0+]
099cd0  mov r8,[r0+]
099cd2  mov r9,[r0+]
099cd4  rets
*/
