// nvm_eeprom_write_field @ 09aad2  (240 bytes)

/* Updates R14-byte field at [R12] from [R13] inside matching Microwire EEPROM block
   (prog_nvm_blocks 0x909AE): verifies pre-CRC (0dee80), copies, recomputes CRC, queues primary &
   backup writes (0e8e36); SRST on invalid block/CRC */

void nvm_eeprom_write_field(ushort param_1,ushort param_2,ushort param_3)

{
  ushort uVar1;
  short sVar2;
  undefined2 uVar3;
  byte bVar4;
  byte bVar5;
  ushort uVar6;
  bool bVar7;
  ushort local_6;
  ushort local_4;
  
  uVar6 = 0x49ae;
  bVar4 = 0;
  bVar7 = false;
  while (((uVar6 != 0 && (*(short *)((uint3)(uVar6 & 0x3fff) + 0xf0000) != 0)) && (!bVar7))) {
    if ((param_1 < *(ushort *)((uint3)(uVar6 & 0x3fff) + 0xf0000)) ||
       ((ushort)(*(short *)((uint3)(uVar6 & 0x3fff) + 0xf0000) +
                *(short *)((uint3)(uVar6 + 2 & 0x3fff) + 0xf0000)) < param_1 + param_3)) {
      uVar6 = uVar6 + 0xc;
      bVar4 = bVar4 + 1;
    }
    else {
      bVar7 = true;
    }
  }
  if (bVar7) {
    uVar1 = *(ushort *)((uint3)(uVar6 & 0x3fff) + 0xf0000);
    sVar2 = lib_crc16_arc_far(0,uVar1 & 0x3fff,
                              *(undefined2 *)((uint3)((uVar1 >> 0xe) << 1) + 0xfe00),
                              *(undefined2 *)((uint3)(uVar6 + 2 & 0x3fff) + 0xf0000));
    if (*(short *)((uint3)(*(ushort *)((uint3)(uVar6 + 4 & 0x3fff) + 0xf0000) & 0x3fff) + 0xf0000)
        == sVar2) {
      local_6 = param_1;
      local_4 = param_2;
      for (bVar5 = 0; bVar5 < param_3; bVar5 = bVar5 + 1) {
        *(undefined1 *)((uint3)(local_6 & 0x3fff) + 0xf0000) =
             *(undefined1 *)((uint3)(local_4 & 0x3fff) + 0xf0000);
        local_6 = local_6 + 1;
        local_4 = local_4 + 1;
      }
      uVar1 = *(ushort *)((uint3)(uVar6 & 0x3fff) + 0xf0000);
      uVar3 = lib_crc16_arc_far(0,uVar1 & 0x3fff,
                                *(undefined2 *)((uint3)((uVar1 >> 0xe) << 1) + 0xfe00),
                                *(undefined2 *)((uint3)(uVar6 + 2 & 0x3fff) + 0xf0000));
      *(undefined2 *)
       ((uint3)(*(ushort *)((uint3)(uVar6 + 4 & 0x3fff) + 0xf0000) & 0x3fff) + 0xf0000) = uVar3;
      nvm_eeprom_queue_write((ushort)bVar4 << 1);
      nvm_eeprom_queue_write(bVar4 * '\x02' + '\x01');
    }
    else {
      sys_srst();
    }
  }
  else {
    __software_reset();
  }
  return;
}


/* ---- disassembly ----
09aad2  mov [-r0],r14
09aad4  mov [-r0],r13
09aad6  mov [-r0],r12
09aad8  mov [-r0],r9
09aada  mov [-r0],r8
09aadc  mov [-r0],r7
09aade  mov [-r0],r6
09aae0  mov r8,#0x49ae
09aae4  movb RL6,#0x0
09aae6  bclr r9.0x0
09aae8  jmpr cc_UC,0x09ab10
09aaea  LAB_09aaea: mov r4,[r8]
09aaec  mov r5,[r0+#0x8]
09aaf0  cmp r4,r5
09aaf2  jmpr cc_UGT,0x09ab0a
09aaf4  mov r4,[r8+#0x2]
09aaf8  mov r2,[r8]
09aafa  add r2,r4
09aafc  mov r4,[r0+#0xc]
09ab00  add r5,r4
09ab02  cmp r5,r2
09ab04  jmpr cc_UGT,0x09ab0a
09ab06  bset r9.0x0
09ab08  jmpr cc_UC,0x09ab10
09ab0a  LAB_09ab0a: add r8,#0xc
09ab0e  addb RL6,#0x1
09ab10  LAB_09ab10: cmp r8,#0x0
09ab12  jmpr cc_EQ,0x09ab1e
09ab14  mov r4,[r8]
09ab16  cmp r4,#0x0
09ab18  jmpr cc_EQ,0x09ab1e
09ab1a  jnb r9.0x0,0x09aaea
09ab1e  LAB_09ab1e: jnb r9.0x0,0x09abb2
09ab22  mov r12,#0x0
09ab24  mov r4,[r8]
09ab26  mov r13,r4
09ab28  mov r14,r13
09ab2a  shr r14,#0xe
09ab2c  shl r14,#0x1
09ab2e  mov r14,[r14+#0xfe00]
09ab32  and r13,#0x3fff
09ab36  mov r4,r8
09ab38  add r4,#0x2
09ab3a  mov r15,[r4]
09ab3c  calls 0x0dee80
09ab40  mov r5,r8
09ab42  add r5,#0x4
09ab44  mov r2,[r5]
09ab46  mov r5,[r2]
09ab48  cmp r5,r4
09ab4a  jmpr cc_NE,0x09abac
09ab4c  movb RL7,#0x0
09ab4e  jmpr cc_UC,0x09ab68
09ab50  LAB_09ab50: mov r4,[r0+#0xa]
09ab54  mov r5,[r0+#0x8]
09ab58  movb [r5],[r4]
09ab5a  add r5,#0x1
09ab5c  mov [r0+#0x8],r5
09ab60  add r4,#0x1
09ab62  mov [r0+#0xa],r4
09ab66  addb RL7,#0x1
09ab68  LAB_09ab68: movbz r4,RL7
09ab6a  mov r5,[r0+#0xc]
09ab6e  cmp r4,r5
09ab70  jmpr cc_C,0x09ab50
09ab72  mov r12,#0x0
09ab74  mov r4,[r8]
09ab76  mov r13,r4
09ab78  mov r14,r13
09ab7a  shr r14,#0xe
09ab7c  shl r14,#0x1
09ab7e  mov r14,[r14+#0xfe00]
09ab82  and r13,#0x3fff
09ab86  mov r15,[r8+#0x2]
09ab8a  calls 0x0dee80
09ab8e  mov r5,[r8+#0x4]
09ab92  mov [r5],r4
09ab94  movbz r4,RL6
09ab96  shl r4,#0x1
09ab98  mov r12,r4
09ab9a  calls 0x0e8e36
09ab9e  movbz r4,RL6
09aba0  shl r4,#0x1
09aba2  addb RL4,#0x1
09aba4  movbz r12,RL4
09aba6  calls 0x0e8e36
09abaa  jmpr cc_UC,0x09abb6
09abac  LAB_09abac: calls 0x09adcc
09abb0  jmpr cc_UC,0x09abb6
09abb2  LAB_09abb2: srst
09abb6  LAB_09abb6: mov r6,[r0+]
09abb8  mov r7,[r0+]
09abba  mov r8,[r0+]
09abbc  mov r9,[r0+]
09abbe  add r0,#0x6
09abc0  rets
*/
