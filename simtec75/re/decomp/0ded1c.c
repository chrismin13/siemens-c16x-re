// nvm_store_fault_mem @ 0ded1c  (312 bytes)

/* write to adaptive +0x236.. only the stored faults whose DTC is flagged non-volatile (bit0 of the
   per-symptom byte in program table 0x90E90, 0x0ded42), each 32-byte record to +0x238, with the
   kept count to +0x236, v_flt_id_flags 0xC81D to +0x378, 0xD1F4 (+0x3F0), 0xE750 (+0x3F2), 0xCBCF
   (+0x3F4), 0xCC0E (+0x3F6), 0xCC40 marker (+0x3F7), via nvm_flash_write (0dfa30). From
   nvm_store_all (0df7d4) */

void nvm_store_fault_mem(void)

{
  ushort uVar1;
  ushort uVar2;
  byte local_2 [2];
  
  local_2[0] = 0;
  uVar2 = 0;
  if (v_flt_count != 0) {
    do {
      uVar1 = uVar2 * 0x20 + 0xd1fa;
      if ((*(byte *)((uint3)(*(short *)((uint3)*(byte *)((uint3)(uVar1 & 0x3fff) + 0x70000) * 8 +
                                       0x90e90) + 0xf +
                             (ushort)*(byte *)((int3)&DAT_00d1fc + (uint3)(uVar2 * 0x20)) & 0x3fff)
                    + 0x70000) & 1) != 0) {
        nvm_flash_write(v_nvm_blk_base + 0x238 + (ushort)local_2[0] * 0x20,
                        v_nvm_blk_base_hi + (ushort)(0xfdc7 < v_nvm_blk_base) +
                        (ushort)CARRY2(v_nvm_blk_base + 0x238,(ushort)local_2[0] * 0x20),uVar1,0x20)
        ;
        local_2[0] = local_2[0] + 1;
      }
      uVar2 = uVar2 + 1;
    } while (uVar2 < v_flt_count);
  }
  nvm_flash_write(v_nvm_blk_base + 0x236,v_nvm_blk_base_hi + (ushort)(0xfdc9 < v_nvm_blk_base),
                  local_2,1);
  nvm_flash_write(v_nvm_blk_base + 0x378,v_nvm_blk_base_hi + (ushort)(0xfc87 < v_nvm_blk_base),
                  0xc81d,0x77);
  nvm_flash_write(v_nvm_blk_base + 0x3f0,v_nvm_blk_base_hi + (ushort)(0xfc0f < v_nvm_blk_base),
                  0xd1f4,2);
  nvm_flash_write(v_nvm_blk_base + 0x3f2,v_nvm_blk_base_hi + (ushort)(0xfc0d < v_nvm_blk_base),
                  0xe750,2);
  nvm_flash_write(v_nvm_blk_base + 0x3f4,v_nvm_blk_base_hi + (ushort)(0xfc0b < v_nvm_blk_base),
                  0xcbcf,1);
  nvm_flash_write(v_nvm_blk_base + 0x3f6,v_nvm_blk_base_hi + (ushort)(0xfc09 < v_nvm_blk_base),
                  0xcc0e,1);
  if ((DAT_00fd46 & 0x1000) == 0) {
    DAT_00cc40 = 0x55;
  }
  else {
    DAT_00cc40 = 0xaa;
  }
  nvm_flash_write(v_nvm_blk_base + 0x3f7,v_nvm_blk_base_hi + (ushort)(0xfc08 < v_nvm_blk_base),
                  0xcc40,1);
  return;
}


/* ---- disassembly ----
0ded1c  sub r0,#0x2
0ded1e  movb RL1,#0x0
0ded20  movb [r0],RL1
0ded22  mov r12,#0x0
0ded24  movbz r13,0xc81a
0ded28  cmp r13,#0x0
0ded2a  jmpr cc_ULE,0x0ded92
0ded2c  LAB_0ded2c: mov r14,r12
0ded2e  shl r14,#0x5
0ded30  movb RL1,[r14+#0xd1fc]
0ded34  movbz r15,RL1
0ded36  mov r13,#0xd1fa
0ded3a  add r13,r14
0ded3c  movb RL1,[r13]
0ded3e  movbz r14,RL1
0ded40  shl r14,#0x3
0ded42  mov r1,[r14+#0x8e90]
0ded46  add r1,#0xf
0ded4a  add r1,r15
0ded4c  movb RL1,[r1]
0ded4e  jnb r1.0x0,0x0ded88
0ded52  mov [-r0],r12
0ded54  mov r14,r13
0ded56  mov r12,0xe76e
0ded5a  mov r13,0xe770
0ded5e  add r12,#0x238
0ded62  addc r13,#0x0
0ded64  movb RL1,[r0+#0x2]
0ded68  movb RL2,[r0+#0x2]
0ded6c  addb RL2,#0x1
0ded6e  movb [r0+#0x2],RL2
0ded72  movbz r15,RL1
0ded74  shl r15,#0x5
0ded76  mov r1,r15
0ded78  ashr r1,#0xf
0ded7a  add r12,r15
0ded7c  addc r13,r1
0ded7e  mov r15,#0x20
0ded82  calls 0x0dfa30
0ded86  mov r12,[r0+]
0ded88  LAB_0ded88: add r12,#0x1
0ded8a  movbz r13,0xc81a
0ded8e  cmp r12,r13
0ded90  jmpr cc_C,0x0ded2c
0ded92  LAB_0ded92: mov r12,0xe76e
0ded96  mov r13,0xe770
0ded9a  add r12,#0x236
0ded9e  addc r13,#0x0
0deda0  mov r14,r0
0deda2  mov r15,#0x1
0deda4  calls 0x0dfa30
0deda8  mov r12,0xe76e
0dedac  mov r13,0xe770
0dedb0  add r12,#0x378
0dedb4  addc r13,#0x0
0dedb6  mov r14,#0xc81d
0dedba  mov r15,#0x77
0dedbe  calls 0x0dfa30
0dedc2  mov r12,0xe76e
0dedc6  mov r13,0xe770
0dedca  add r12,#0x3f0
0dedce  addc r13,#0x0
0dedd0  mov r14,#0xd1f4
0dedd4  mov r15,#0x2
0dedd6  calls 0x0dfa30
0dedda  mov r12,0xe76e
0dedde  mov r13,0xe770
0dede2  add r12,#0x3f2
0dede6  addc r13,#0x0
0dede8  mov r14,#0xe750
0dedec  mov r15,#0x2
0dedee  calls 0x0dfa30
0dedf2  mov r12,0xe76e
0dedf6  mov r13,0xe770
0dedfa  add r12,#0x3f4
0dedfe  addc r13,#0x0
0dee00  mov r14,#0xcbcf
0dee04  mov r15,#0x1
0dee06  calls 0x0dfa30
0dee0a  mov r12,0xe76e
0dee0e  mov r13,0xe770
0dee12  add r12,#0x3f6
0dee16  addc r13,#0x0
0dee18  mov r14,#0xcc0e
0dee1c  mov r15,#0x1
0dee1e  calls 0x0dfa30
0dee22  jnb 0xfd46.0xc,0x0dee30
0dee26  movb RL1,#0xaa
0dee2a  movb 0xcc40,RL1
0dee2e  jmpr cc_UC,0x0dee38
0dee30  LAB_0dee30: movb RL1,#0x55
0dee34  movb 0xcc40,RL1
0dee38  LAB_0dee38: mov r12,0xe76e
0dee3c  mov r13,0xe770
0dee40  add r12,#0x3f7
0dee44  addc r13,#0x0
0dee46  mov r14,#0xcc40
0dee4a  mov r15,#0x1
0dee4c  calls 0x0dfa30
0dee50  add r0,#0x2
0dee52  rets
*/
