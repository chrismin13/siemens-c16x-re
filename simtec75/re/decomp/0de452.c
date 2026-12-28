// nvm_load_start_adapt @ 0de452  (132 bytes)

/* restore start-enrichment adaptation 0xC1DE/0xC1DF/0xC1E0 and saved fuel level 0xCB66 from
   adaptive +0x550..+0x553 (0x0de46a..); marker +0x554 == 0xAA -> 0xFD6A.3. Reset bit 0xE778.11 ->
   fuel_start_adapt_load defaults (0aacd2), 0xFD6A.3 clear. From nvm_app_restore_all (0dcc36) and
   nvm_store_all (0df7d4) */

void nvm_load_start_adapt(void)

{
  if ((v_nvm_reset_mask_b & 0x800) == 0) {
    DAT_00c1de = *(undefined1 *)
                  ((uint3)(v_nvm_blk_base + 0x550) +
                  (uint3)(v_nvm_blk_base_hi + (ushort)(0xfaaf < v_nvm_blk_base)) * 0x10000);
    DAT_00c1df = *(undefined1 *)
                  ((uint3)(v_nvm_blk_base + 0x551) +
                  (uint3)(v_nvm_blk_base_hi + (ushort)(0xfaae < v_nvm_blk_base)) * 0x10000);
    DAT_00c1e0 = *(undefined1 *)
                  ((uint3)(v_nvm_blk_base + 0x552) +
                  (uint3)(v_nvm_blk_base_hi + (ushort)(0xfaad < v_nvm_blk_base)) * 0x10000);
    v_fuel_lvl_saved =
         *(undefined1 *)
          ((uint3)(v_nvm_blk_base + 0x553) +
          (uint3)(v_nvm_blk_base_hi + (ushort)(0xfaac < v_nvm_blk_base)) * 0x10000);
    if (*(char *)((uint3)(v_nvm_blk_base + 0x554) +
                 (uint3)(v_nvm_blk_base_hi + (ushort)(0xfaab < v_nvm_blk_base)) * 0x10000) == -0x56)
    {
      v_tps_start_flags = v_tps_start_flags | 8;
      return;
    }
  }
  else {
    fuel_start_adapt_load();
  }
  v_tps_start_flags = v_tps_start_flags & 0xfff7;
  return;
}


/* ---- disassembly ----
0de452  mov r12,0xe778
0de456  jb r12.0xb,0x0de4ce
0de45a  mov r13,0xe76e
0de45e  mov r14,0xe770
0de462  add r13,#0x550
0de466  addc r14,#0x0
0de468  exts r14, #0x1
0de46a  movb RL1,[r13]
0de46c  movb 0xc1de,RL1
0de470  mov r13,0xe76e
0de474  mov r14,0xe770
0de478  add r13,#0x551
0de47c  addc r14,#0x0
0de47e  exts r14, #0x1
0de480  movb RL2,[r13]
0de482  movb 0xc1df,RL2
0de486  mov r13,0xe76e
0de48a  mov r14,0xe770
0de48e  add r13,#0x552
0de492  addc r14,#0x0
0de494  exts r14, #0x1
0de496  movb RL3,[r13]
0de498  movb 0xc1e0,RL3
0de49c  mov r13,0xe76e
0de4a0  mov r14,0xe770
0de4a4  add r13,#0x553
0de4a8  addc r14,#0x0
0de4aa  exts r14, #0x1
0de4ac  movb RL4,[r13]
0de4ae  movb 0xcb66,RL4
0de4b2  mov r13,0xe76e
0de4b6  mov r14,0xe770
0de4ba  add r13,#0x554
0de4be  addc r14,#0x0
0de4c0  exts r14, #0x1
0de4c2  movb RL5,[r13]
0de4c4  cmpb RL5,#0xaa
0de4c8  jmpr cc_NE,0x0de4d2
0de4ca  bset 0xfd6a.0x3
0de4cc  rets
0de4ce  LAB_0de4ce: calls 0x0aacd2
0de4d2  LAB_0de4d2: bclr 0xfd6a.0x3
0de4d4  rets
*/
