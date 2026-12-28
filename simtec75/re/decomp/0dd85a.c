// nvm_load_knock_adapt @ 0dd85a  (128 bytes)

/* restore the 240-byte per-cylinder knock-adaptation table 0xC96A from adaptive +0x118 (0x0dd876),
   clamping any byte > 0x80 down to 0x80 (neutral), plus the global cell 0xCA75 from +0x208. Reset
   bit 0xE776.0 -> all 0x80. From nvm_app_restore_all (0dcc36) and nvm_store_all (0df7d4) */

void nvm_load_knock_adapt(void)

{
  bool bVar1;
  ushort uVar2;
  ushort uVar3;
  ushort uVar4;
  ushort uVar5;
  
  uVar4 = 0xc96a;
  if ((v_nvm_reset_mask_a & 1) == 0) {
    uVar3 = v_nvm_blk_base + 0x118;
    uVar5 = v_nvm_blk_base_hi + (ushort)(0xfee7 < v_nvm_blk_base);
    uVar2 = 0;
    do {
      if (*(byte *)((uint3)uVar3 + (uint3)uVar5 * 0x10000) < 0x81) {
        *(undefined1 *)((uint3)(uVar4 & 0x3fff) + 0x70000) =
             *(undefined1 *)((uint3)uVar3 + (uint3)uVar5 * 0x10000);
      }
      else {
        *(undefined1 *)((uint3)(uVar4 & 0x3fff) + 0x70000) = 0x80;
      }
      bVar1 = 0xfffe < uVar3;
      uVar3 = uVar3 + 1;
      uVar5 = uVar5 + bVar1;
      uVar4 = uVar4 + 1;
      uVar2 = uVar2 + 1;
    } while (uVar2 < 0xf0);
    uVar4 = v_nvm_blk_base_hi + (ushort)(0xfdf7 < v_nvm_blk_base);
    if (*(byte *)((uint3)(v_nvm_blk_base + 0x208) + (uint3)uVar4 * 0x10000) < 0x81) {
      v_knk_adapt_global = *(undefined1 *)((uint3)(v_nvm_blk_base + 0x208) + (uint3)uVar4 * 0x10000)
      ;
      return;
    }
  }
  else {
    uVar3 = 0;
    do {
      *(undefined1 *)((uint3)(uVar4 & 0x3fff) + 0x70000) = 0x80;
      uVar4 = uVar4 + 1;
      uVar3 = uVar3 + 1;
    } while (uVar3 < 0xf0);
  }
  v_knk_adapt_global = 0x80;
  return;
}


/* ---- disassembly ----
0dd85a  mov r13,#0xc96a
0dd85e  mov r12,0xe776
0dd862  jb r12.0x0,0x0dd8be
0dd866  mov r14,0xe76e
0dd86a  mov r15,0xe770
0dd86e  add r14,#0x118
0dd872  addc r15,#0x0
0dd874  mov r12,#0x0
0dd876  LAB_0dd876: exts r15, #0x1
0dd878  movb RL1,[r14]
0dd87a  cmpb RL1,#0x80
0dd87e  jmpr cc_ULE,0x0dd888
0dd880  movb RL1,#0x80
0dd884  movb [r13],RL1
0dd886  jmpr cc_UC,0x0dd88e
0dd888  LAB_0dd888: exts r15, #0x1
0dd88a  movb RL1,[r14]
0dd88c  movb [r13],RL1
0dd88e  LAB_0dd88e: add r14,#0x1
0dd890  addc r15,#0x0
0dd892  add r13,#0x1
0dd894  add r12,#0x1
0dd896  cmp r12,#0xf0
0dd89a  jmpr cc_C,0x0dd876
0dd89c  mov r1,0xe76e
0dd8a0  mov r2,0xe770
0dd8a4  add r1,#0x208
0dd8a8  addc r2,#0x0
0dd8aa  exts r2, #0x1
0dd8ac  movb RL3,[r1]
0dd8ae  cmpb RL3,#0x80
0dd8b2  jmpr cc_UGT,0x0dd8d0
0dd8b4  exts r2, #0x1
0dd8b6  movb RL1,[r1]
0dd8b8  movb 0xca75,RL1
0dd8bc  rets
0dd8be  LAB_0dd8be: mov r12,#0x0
0dd8c0  LAB_0dd8c0: movb RL1,#0x80
0dd8c4  movb [r13],RL1
0dd8c6  add r13,#0x1
0dd8c8  add r12,#0x1
0dd8ca  cmp r12,#0xf0
0dd8ce  jmpr cc_C,0x0dd8c0
0dd8d0  LAB_0dd8d0: movb RL1,#0x80
0dd8d4  movb 0xca75,RL1
0dd8d8  rets
*/
