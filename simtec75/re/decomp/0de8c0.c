// nvm_imm_start_bit @ 0de8c0  (92 bytes)

/* burn one start bit: build 14 words of 0xFFFF on the stack, shift each right once per zero already
   counted in 0xCC99 up to 0xCC99 (so the live word loses one more 1-bit), then write the 0x1C-byte
   block to adaptive +0x7D4 (slot +0x7E4, outside the CRC) via nvm_flash_write (0dfa30). Called from
   nvm_load_imm (0dcfb4) at every start with the ADC off; max ~201 starts per slot */

void nvm_imm_start_bit(void)

{
  undefined1 *puVar1;
  byte bVar2;
  byte bVar3;
  undefined1 auStack_1c [28];
  
  bVar2 = 0;
  bVar3 = 0;
  do {
    puVar1 = auStack_1c + (ushort)bVar2 * 2;
    *(undefined2 *)((uint3)((ushort)puVar1 & 0x3fff) + 0x70000) = 0xffff;
    if ((1 < *(ushort *)((uint3)((ushort)puVar1 & 0x3fff) + 0x70000)) && (bVar3 < v_imm_start_cnt))
    {
      do {
        *(ushort *)((uint3)((ushort)puVar1 & 0x3fff) + 0x70000) =
             *(ushort *)((uint3)((ushort)puVar1 & 0x3fff) + 0x70000) >> 1;
        bVar3 = bVar3 + 1;
        if (*(ushort *)((uint3)((ushort)puVar1 & 0x3fff) + 0x70000) < 2) break;
      } while (bVar3 < v_imm_start_cnt);
    }
    bVar2 = bVar2 + 1;
    if (0xd < bVar2) {
      nvm_flash_write(v_nvm_blk_base + 0x7d4,v_nvm_blk_base_hi + (ushort)(0xf82b < v_nvm_blk_base),
                      auStack_1c,0x1c);
      return;
    }
  } while( true );
}


/* ---- disassembly ----
0de8c0  sub r0,#0x1c
0de8c4  movb RL1,#0x0
0de8c6  movb RL2,#0x0
0de8c8  LAB_0de8c8: mov r13,#0xffff
0de8cc  mov r12,r0
0de8ce  movbz r14,RL1
0de8d0  shl r14,#0x1
0de8d2  add r12,r14
0de8d4  mov [r12],r13
0de8d6  mov r14,[r12]
0de8d8  cmp r14,#0x1
0de8da  jmpr cc_ULE,0x0de8f6
0de8dc  cmpb RL2,0xcc99
0de8e0  jmpr cc_NC,0x0de8f6
0de8e2  LAB_0de8e2: mov r13,[r12]
0de8e4  shr r13,#0x1
0de8e6  mov [r12],r13
0de8e8  addb RL2,#0x1
0de8ea  mov r13,[r12]
0de8ec  cmp r13,#0x1
0de8ee  jmpr cc_ULE,0x0de8f6
0de8f0  cmpb RL2,0xcc99
0de8f4  jmpr cc_C,0x0de8e2
0de8f6  LAB_0de8f6: addb RL1,#0x1
0de8f8  cmpb RL1,#0xe
0de8fc  jmpr cc_C,0x0de8c8
0de8fe  mov r12,0xe76e
0de902  mov r13,0xe770
0de906  add r12,#0x7d4
0de90a  addc r13,#0x0
0de90c  mov r14,r0
0de90e  mov r15,#0x1c
0de912  calls 0x0dfa30
0de916  add r0,#0x1c
0de91a  rets
*/
