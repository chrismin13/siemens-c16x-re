// nvm_load_fault_mem @ 0dd982  (348 bytes)

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* restore the fault memory: count 0xC81A (<= 10) from adaptive +0x236, then count*32-byte records
   to v_flt_tab 0xD1FA from +0x238, rebuild the 0xFD9E active bitmap for id-flagged faults,
   v_flt_id_flags 0xC81D[1..0x76] from +0x378, 0xCBCF (+0x3F4), 0xCC0E (+0x3F6), 0xCC40/0xFD46.12
   (+0x3F7). Count > 10 or reset bit 0xE776.14 -> empty memory (0xD1F4 = 0xD1F6, all ids flag 4).
   From nvm_app_restore_all (0dcc36) */

void nvm_load_fault_mem(void)

{
  bool bVar1;
  ushort uVar2;
  ushort uVar3;
  ushort uVar4;
  ushort uVar5;
  
  if ((v_nvm_reset_mask_a & 0x4000) == 0) {
    uVar2 = v_nvm_blk_base_hi + (ushort)(0xfdc9 < v_nvm_blk_base);
    if (*(byte *)((uint3)(v_nvm_blk_base + 0x236) + (uint3)uVar2 * 0x10000) < 0xb) {
      v_flt_count = *(byte *)((uint3)(v_nvm_blk_base + 0x236) + (uint3)uVar2 * 0x10000);
      _v_rom_fault_src = 0;
      uVar2 = 0;
      uVar3 = 0xd1fa;
      uVar4 = v_nvm_blk_base + 0x238;
      uVar5 = v_nvm_blk_base_hi + (ushort)(0xfdc7 < v_nvm_blk_base);
      if (v_flt_count != 0) {
        do {
          bVar1 = 0xfffe < uVar4;
          *(undefined1 *)((uint3)(uVar3 & 0x3fff) + 0x70000) =
               *(undefined1 *)((uint3)uVar4 + (uint3)uVar5 * 0x10000);
          uVar2 = uVar2 + 1;
          uVar3 = uVar3 + 1;
          uVar4 = uVar4 + 1;
          uVar5 = uVar5 + bVar1;
        } while (uVar2 < (ushort)v_flt_count * 0x20);
      }
      uVar2 = 0;
      if (v_flt_count != 0) {
        do {
          uVar3 = uVar2 * 0x20;
          if (((&DAT_00d1fe)[uVar3] & 2) != 0) {
            uVar4 = (ushort)((byte)(&v_flt_tab)[uVar3] >> 4) * 2 - 0x262;
            *(ushort *)((uint3)(uVar4 & 0x3fff) + 0x70000) =
                 *(ushort *)((uint3)(uVar4 & 0x3fff) + 0x70000) |
                 1 << ((byte)(&v_flt_tab)[uVar3] & 0xf);
          }
          *(byte *)((uint3)(uVar3 + 0xd1ff & 0x3fff) + 0x70000) =
               *(byte *)((uint3)(uVar3 + 0xd1ff & 0x3fff) + 0x70000) & 0xfe;
          uVar2 = uVar2 + 1;
        } while (uVar2 < v_flt_count);
      }
      uVar2 = 1;
      do {
        (&v_flt_id_flags)[uVar2] =
             *(undefined1 *)
              ((uint3)(v_nvm_blk_base + 0x378 + uVar2) +
              (uint3)(v_nvm_blk_base_hi + (ushort)(0xfc87 < v_nvm_blk_base) +
                     (ushort)CARRY2(v_nvm_blk_base + 0x378,uVar2)) * 0x10000);
        uVar2 = uVar2 + 1;
      } while (uVar2 < 0x77);
      DAT_00cbcf = (undefined1)*(undefined2 *)(v_nvm_blk_base + 0x3f4);
      v_p0704_cnt = *(undefined1 *)
                     ((uint3)(v_nvm_blk_base + 0x3f6) +
                     (uint3)(v_nvm_blk_base_hi + (ushort)(0xfc09 < v_nvm_blk_base)) * 0x10000);
      DAT_00cc40 = *(char *)((uint3)(v_nvm_blk_base + 0x3f7) +
                            (uint3)(v_nvm_blk_base_hi + (ushort)(0xfc08 < v_nvm_blk_base)) * 0x10000
                            );
      if (DAT_00cc40 != -0x56) {
        if (DAT_00cc40 != 'U') {
          return;
        }
        DAT_00fd46 = DAT_00fd46 & 0xefff;
        return;
      }
      DAT_00fd46 = DAT_00fd46 | 0x1000;
      return;
    }
  }
  DAT_00d1f4 = DAT_00d1f6;
  v_flt_count = 0;
  uVar2 = 1;
  do {
    (&v_flt_id_flags)[uVar2] = 4;
    uVar2 = uVar2 + 1;
  } while (uVar2 < 0x77);
  v_p0704_cnt = 0;
  return;
}


/* ---- disassembly ----
0dd982  mov r12,0xe776
0dd986  jnb r12.0xe,0x0dd98e
0dd98a  jmpa cc_UC,0x0ddabc
0dd98e  LAB_0dd98e: mov r12,0xe76e
0dd992  mov r13,0xe770
0dd996  add r12,#0x236
0dd99a  addc r13,#0x0
0dd99c  exts r13, #0x1
0dd99e  movb RL1,[r12]
0dd9a0  cmpb RL1,#0xa
0dd9a4  jmpa cc_UGT,0x0ddabc
0dd9a8  exts r13, #0x1
0dd9aa  movb RL1,[r12]
0dd9ac  movb 0xc81a,RL1
0dd9b0  mov 0xe750,0xff1c
0dd9b4  mov r14,0xe76e
0dd9b8  mov r15,0xe770
0dd9bc  add r14,#0x238
0dd9c0  addc r15,#0x0
0dd9c2  mov r13,#0xd1fa
0dd9c6  mov r12,#0x0
0dd9c8  movbz r2,RL1
0dd9ca  shl r2,#0x5
0dd9cc  cmp r2,#0x0
0dd9ce  jmpr cc_ULE,0x0dd9ee
0dd9d0  LAB_0dd9d0: mov r2,r14
0dd9d2  mov r3,r15
0dd9d4  add r14,#0x1
0dd9d6  addc r15,#0x0
0dd9d8  exts r3, #0x1
0dd9da  movb RL1,[r2]
0dd9dc  mov r2,r13
0dd9de  add r13,#0x1
0dd9e0  movb [r2],RL1
0dd9e2  add r12,#0x1
0dd9e4  movbz r1,0xc81a
0dd9e8  shl r1,#0x5
0dd9ea  cmp r1,r12
0dd9ec  jmpr cc_UGT,0x0dd9d0
0dd9ee  LAB_0dd9ee: mov r12,#0x0
0dd9f0  movbz r13,0xc81a
0dd9f4  cmp r13,#0x0
0dd9f6  jmpr cc_ULE,0x0dda38
0dd9f8  LAB_0dd9f8: mov r13,r12
0dd9fa  shl r13,#0x5
0dd9fc  movb RL1,[r13+#0xd1fe]
0dda00  jnb r1.0x1,0x0dda22
0dda04  movb RL1,[r13+#0xd1fa]
0dda08  mov r14,#0xfd9e
0dda0c  movbz r2,RL1
0dda0e  shr r2,#0x4
0dda10  shl r2,#0x1
0dda12  add r14,r2
0dda14  mov r15,[r14]
0dda16  and r1,#0xf
0dda1a  mov r2,#0x1
0dda1c  shl r2,r1
0dda1e  or r15,r2
0dda20  mov [r14],r15
0dda22  LAB_0dda22: mov r14,#0xd1ff
0dda26  add r14,r13
0dda28  movb RL1,[r14]
0dda2a  bclr r1.0x0
0dda2c  movb [r14],RL1
0dda2e  add r12,#0x1
0dda30  movbz r13,0xc81a
0dda34  cmp r12,r13
0dda36  jmpr cc_C,0x0dd9f8
0dda38  LAB_0dda38: mov r12,#0x1
0dda3a  LAB_0dda3a: mov r13,0xe76e
0dda3e  mov r14,0xe770
0dda42  add r13,#0x378
0dda46  addc r14,#0x0
0dda48  mov r15,r12
0dda4a  mov r1,#0x0
0dda4c  add r13,r15
0dda4e  addc r14,r1
0dda50  exts r14, #0x1
0dda52  movb RL2,[r13]
0dda54  movb [r12+#0xc81d],RL2
0dda58  add r12,#0x1
0dda5a  cmp r12,#0x77
0dda5e  jmpr cc_C,0x0dda3a
0dda60  mov r12,0xe76e
0dda64  mov r13,0xe770
0dda68  add r12,#0x3f4
0dda6c  addc r13,#0x0
0dda6e  exts r13, #0x1
0dda70  mov r12,[r12]
0dda72  mov r2,r12
0dda74  movb 0xcbcf,RL2
0dda78  mov r12,0xe76e
0dda7c  mov r13,0xe770
0dda80  add r12,#0x3f6
0dda84  addc r13,#0x0
0dda86  exts r13, #0x1
0dda88  movb RL3,[r12]
0dda8a  movb 0xcc0e,RL3
0dda8e  mov r12,0xe76e
0dda92  mov r13,0xe770
0dda96  add r12,#0x3f7
0dda9a  addc r13,#0x0
0dda9c  exts r13, #0x1
0dda9e  movb RL4,[r12]
0ddaa0  movb 0xcc40,RL4
0ddaa4  cmpb RL4,#0xaa
0ddaa8  jmpr cc_NE,0x0ddaae
0ddaaa  bset 0xfd46.0xc
0ddaac  rets
0ddaae  LAB_0ddaae: movb RL1,0xcc40
0ddab2  cmpb RL1,#0x55
0ddab6  jmpr cc_NE,0x0ddadc
0ddab8  bclr 0xfd46.0xc
0ddaba  rets
0ddabc  LAB_0ddabc: mov r12,0xd1f6
0ddac0  mov 0xd1f4,r12
0ddac4  movb 0xc81a,0xff1c
0ddac8  mov r12,#0x1
0ddaca  LAB_0ddaca: movb RL1,#0x4
0ddacc  movb [r12+#0xc81d],RL1
0ddad0  add r12,#0x1
0ddad2  cmp r12,#0x77
0ddad6  jmpr cc_C,0x0ddaca
0ddad8  movb 0xcc0e,0xff1c
0ddadc  LAB_0ddadc: rets
*/
