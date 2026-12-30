// nvm_eeprom_save_group @ 0e968a  (116 bytes)

/* Saves all EEPROM blocks in prog_nvm_blocks (0x909AE) matching group R12: runs pre-save cb,
   updates CRC-16 via 0dee80, queues primary copy write via 0e8e36 */

void nvm_eeprom_save_group(char param_1)

{
  ushort uVar1;
  undefined2 uVar2;
  byte bVar3;
  ushort uVar4;
  
  uVar4 = 0x49ae;
  bVar3 = 0;
  while (((uVar4 != 0 && (*(short *)((uint3)(uVar4 & 0x3fff) + 0xf0000) != 0)) &&
         (*(short *)((uint3)(uVar4 + 2 & 0x3fff) + 0xf0000) != 0))) {
    if (*(char *)((uint3)(uVar4 + 10 & 0x3fff) + 0xf0000) == param_1) {
      sys_call_far_r4r5();
      uVar1 = *(ushort *)((uint3)(uVar4 & 0x3fff) + 0xf0000);
      uVar2 = lib_crc16_arc_far(0,uVar1 & 0x3fff,
                                *(undefined2 *)((uint3)((uVar1 >> 0xe) << 1) + 0xfe00),
                                *(undefined2 *)((uint3)(uVar4 + 2 & 0x3fff) + 0xf0000));
      *(undefined2 *)
       ((uint3)(*(ushort *)((uint3)(uVar4 + 4 & 0x3fff) + 0xf0000) & 0x3fff) + 0xf0000) = uVar2;
      nvm_eeprom_queue_write((ushort)bVar3 << 1);
    }
    bVar3 = bVar3 + 1;
    uVar4 = uVar4 + 0xc;
  }
  return;
}


/* ---- disassembly ----
0e968a  mov [-r0],r12
0e968c  mov [-r0],r9
0e968e  mov [-r0],r6
0e9690  mov r9,#0x49ae
0e9694  movb RL6,#0x0
0e9696  jmpr cc_UC,0x0e96e4
0e9698  LAB_0e9698: movb RL4,[r9+#0xa]
0e969c  movb RL5,[r0+#0x4]
0e96a0  cmpb RL4,RL5
0e96a2  jmpr cc_NE,0x0e96de
0e96a4  mov r4,r9
0e96a6  add r4,#0x6
0e96a8  mov r10,r4
0e96aa  mov r4,[r10+]
0e96ac  mov r5,[r10]
0e96ae  calls 0x0df536
0e96b2  mov r12,#0x0
0e96b4  mov r4,[r9]
0e96b6  mov r13,r4
0e96b8  mov r14,r13
0e96ba  shr r14,#0xe
0e96bc  shl r14,#0x1
0e96be  mov r14,[r14+#0xfe00]
0e96c2  and r13,#0x3fff
0e96c6  mov r15,[r9+#0x2]
0e96ca  calls 0x0dee80
0e96ce  mov r5,[r9+#0x4]
0e96d2  mov [r5],r4
0e96d4  movbz r4,RL6
0e96d6  shl r4,#0x1
0e96d8  mov r12,r4
0e96da  calls 0x0e8e36
0e96de  LAB_0e96de: addb RL6,#0x1
0e96e0  add r9,#0xc
0e96e4  LAB_0e96e4: cmp r9,#0x0
0e96e6  jmpr cc_EQ,0x0e96f6
0e96e8  mov r4,[r9]
0e96ea  cmp r4,#0x0
0e96ec  jmpr cc_EQ,0x0e96f6
0e96ee  mov r4,[r9+#0x2]
0e96f2  cmp r4,#0x0
0e96f4  jmpr cc_UGT,0x0e9698
0e96f6  LAB_0e96f6: mov r6,[r0+]
0e96f8  mov r9,[r0+]
0e96fa  add r0,#0x2
0e96fc  rets
*/
