// nvm_store_cam_ref @ 0df1be  (86 bytes)

/* write the cam reference to adaptive +0x4AE/+0x4AF: from 0xCC42/0xCC43 when a fresh value was
   learned (0xFD9E.1 or not 0xFD3C.1), otherwise the stored 0xCD40/0xCD41 (0x0df1c0), via
   nvm_flash_write (0dfa30). From nvm_store_all (0df7d4) */

void nvm_store_cam_ref(void)

{
  undefined1 uStack_2;
  undefined1 uStack_1;
  
  nvm_flash_write(v_nvm_blk_base + 0x4ae,v_nvm_blk_base_hi + (ushort)(0xfb51 < v_nvm_blk_base),
                  &uStack_2,1);
  nvm_flash_write(v_nvm_blk_base + 0x4af,v_nvm_blk_base_hi + (ushort)(0xfb50 < v_nvm_blk_base),
                  &uStack_1,1);
  return;
}


/* ---- disassembly ----
0df1be  sub r0,#0x2
0df1c0  jb 0xfd9e.0x1,0x0df1c8
0df1c4  jnb 0xfd3c.0x1,0x0df1d6
0df1c8  LAB_0df1c8: movb [r0],0xcc42
0df1cc  movb RL1,0xcc43
0df1d0  movb [r0+#0x1],RL1
0df1d4  jmpr cc_UC,0x0df1e2
0df1d6  LAB_0df1d6: movb [r0],0xcd40
0df1da  movb RL1,0xcd41
0df1de  movb [r0+#0x1],RL1
0df1e2  LAB_0df1e2: mov r12,0xe76e
0df1e6  mov r13,0xe770
0df1ea  add r12,#0x4ae
0df1ee  addc r13,#0x0
0df1f0  mov r14,r0
0df1f2  mov r15,#0x1
0df1f4  calls 0x0dfa30
0df1f8  mov r12,0xe76e
0df1fc  mov r13,0xe770
0df200  add r12,#0x4af
0df204  addc r13,#0x0
0df206  mov r14,#0x1
0df208  add r14,r0
0df20a  mov r15,#0x1
0df20c  calls 0x0dfa30
0df210  add r0,#0x2
0df212  rets
*/
