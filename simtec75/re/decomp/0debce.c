// nvm_store_knock_adapt @ 0debce  (90 bytes)

/* decay then write knock adaptation: add cal 0x701BF (3) to every cell of 0xC96A clamped to 0x80
   (0x0debd0..0x0debf2, relaxes learned retard toward neutral each save), then write the 240 bytes
   to adaptive +0x118 and the global 0xCA75 to +0x208 via nvm_flash_write (0dfa30). From
   nvm_store_all (0df7d4) */

void nvm_store_knock_adapt(void)

{
  ushort uVar1;
  ushort uVar2;
  
  uVar2 = 0;
  do {
    uVar1 = uVar2 + 0xc96a;
    *(char *)((uint3)(uVar1 & 0x3fff) + 0x70000) =
         *(char *)((uint3)(uVar1 & 0x3fff) + 0x70000) + c_knk_adapt_decay;
    if (0x80 < *(byte *)((uint3)(uVar1 & 0x3fff) + 0x70000)) {
      *(undefined1 *)((uint3)(uVar1 & 0x3fff) + 0x70000) = 0x80;
    }
    uVar2 = uVar2 + 1;
  } while (uVar2 < 0xf0);
  nvm_flash_write(v_nvm_blk_base + 0x118,v_nvm_blk_base_hi + (ushort)(0xfee7 < v_nvm_blk_base),
                  0xc96a,0xf0);
  nvm_flash_write(v_nvm_blk_base + 0x208,v_nvm_blk_base_hi + (ushort)(0xfdf7 < v_nvm_blk_base),
                  0xca75,1);
  return;
}


/* ---- disassembly ----
0debce  mov r12,#0x0
0debd0  LAB_0debd0: mov r13,#0xc96a
0debd4  add r13,r12
0debd6  movb RL1,[r13]
0debd8  addb RL1,0x1bf
0debdc  movb [r13],RL1
0debde  movb RL1,[r13]
0debe0  cmpb RL1,#0x80
0debe4  jmpr cc_ULE,0x0debec
0debe6  movb RL1,#0x80
0debea  movb [r13],RL1
0debec  LAB_0debec: add r12,#0x1
0debee  cmp r12,#0xf0
0debf2  jmpr cc_C,0x0debd0
0debf4  mov r12,0xe76e
0debf8  mov r13,0xe770
0debfc  add r12,#0x118
0dec00  addc r13,#0x0
0dec02  mov r14,#0xc96a
0dec06  mov r15,#0xf0
0dec0a  calls 0x0dfa30
0dec0e  mov r12,0xe76e
0dec12  mov r13,0xe770
0dec16  add r12,#0x208
0dec1a  addc r13,#0x0
0dec1c  mov r14,#0xca75
0dec20  mov r15,#0x1
0dec22  calls 0x0dfa30
0dec26  rets
*/
