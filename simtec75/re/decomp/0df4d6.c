// nvm_store_cam_adapt @ 0df4d6  (342 bytes)

/* write v_cam_in/ex_hold_adapt (+0x4EE/+0x50E), 0xD3EE..0xD3FA, 0xC948..0xC94D (+0x52E..+0x53F) */

void nvm_store_cam_adapt(void)

{
  nvm_flash_write(v_nvm_blk_base + 0x4ee,v_nvm_blk_base_hi + (ushort)(0xfb11 < v_nvm_blk_base),
                  0xcf96,0x20);
  nvm_flash_write(v_nvm_blk_base + 0x50e,v_nvm_blk_base_hi + (ushort)(0xfaf1 < v_nvm_blk_base),
                  0xcfb6,0x20);
  nvm_flash_write(v_nvm_blk_base + 0x532,v_nvm_blk_base_hi + (ushort)(0xfacd < v_nvm_blk_base),
                  0xd3f0,2);
  nvm_flash_write(v_nvm_blk_base + 0x534,v_nvm_blk_base_hi + (ushort)(0xfacb < v_nvm_blk_base),
                  0xd3f4,2);
  nvm_flash_write(v_nvm_blk_base + 0x52e,v_nvm_blk_base_hi + (ushort)(0xfad1 < v_nvm_blk_base),
                  0xd3ee,2);
  nvm_flash_write(v_nvm_blk_base + 0x530,v_nvm_blk_base_hi + (ushort)(0xfacf < v_nvm_blk_base),
                  0xd3f2,2);
  nvm_flash_write(v_nvm_blk_base + 0x536,v_nvm_blk_base_hi + (ushort)(0xfac9 < v_nvm_blk_base),
                  0xd3f8,2);
  nvm_flash_write(v_nvm_blk_base + 0x538,v_nvm_blk_base_hi + (ushort)(0xfac7 < v_nvm_blk_base),
                  0xd3fa,2);
  nvm_flash_write(v_nvm_blk_base + 0x53a,v_nvm_blk_base_hi + (ushort)(0xfac5 < v_nvm_blk_base),
                  0xc948,1);
  nvm_flash_write(v_nvm_blk_base + 0x53b,v_nvm_blk_base_hi + (ushort)(0xfac4 < v_nvm_blk_base),
                  0xc94b,1);
  nvm_flash_write(v_nvm_blk_base + 0x53c,v_nvm_blk_base_hi + (ushort)(0xfac3 < v_nvm_blk_base),
                  0xc949,1);
  nvm_flash_write(v_nvm_blk_base + 0x53d,v_nvm_blk_base_hi + (ushort)(0xfac2 < v_nvm_blk_base),
                  0xc94c,1);
  nvm_flash_write(v_nvm_blk_base + 0x53e,v_nvm_blk_base_hi + (ushort)(0xfac1 < v_nvm_blk_base),
                  0xc94a,1);
  nvm_flash_write(v_nvm_blk_base + 0x53f,v_nvm_blk_base_hi + (ushort)(0xfac0 < v_nvm_blk_base),
                  0xc94d,1);
  return;
}


/* ---- disassembly ----
0df4d6  mov r12,0xe76e
0df4da  mov r13,0xe770
0df4de  add r12,#0x4ee
0df4e2  addc r13,#0x0
0df4e4  mov r14,#0xcf96
0df4e8  mov r15,#0x20
0df4ec  calls 0x0dfa30
0df4f0  mov r12,0xe76e
0df4f4  mov r13,0xe770
0df4f8  add r12,#0x50e
0df4fc  addc r13,#0x0
0df4fe  mov r14,#0xcfb6
0df502  mov r15,#0x20
0df506  calls 0x0dfa30
0df50a  mov r12,0xe76e
0df50e  mov r13,0xe770
0df512  add r12,#0x532
0df516  addc r13,#0x0
0df518  mov r14,#0xd3f0
0df51c  mov r15,#0x2
0df51e  calls 0x0dfa30
0df522  mov r12,0xe76e
0df526  mov r13,0xe770
0df52a  add r12,#0x534
0df52e  addc r13,#0x0
0df530  mov r14,#0xd3f4
0df534  mov r15,#0x2
0df536  calls 0x0dfa30
0df53a  mov r12,0xe76e
0df53e  mov r13,0xe770
0df542  add r12,#0x52e
0df546  addc r13,#0x0
0df548  mov r14,#0xd3ee
0df54c  mov r15,#0x2
0df54e  calls 0x0dfa30
0df552  mov r12,0xe76e
0df556  mov r13,0xe770
0df55a  add r12,#0x530
0df55e  addc r13,#0x0
0df560  mov r14,#0xd3f2
0df564  mov r15,#0x2
0df566  calls 0x0dfa30
0df56a  mov r12,0xe76e
0df56e  mov r13,0xe770
0df572  add r12,#0x536
0df576  addc r13,#0x0
0df578  mov r14,#0xd3f8
0df57c  mov r15,#0x2
0df57e  calls 0x0dfa30
0df582  mov r12,0xe76e
0df586  mov r13,0xe770
0df58a  add r12,#0x538
0df58e  addc r13,#0x0
0df590  mov r14,#0xd3fa
0df594  mov r15,#0x2
0df596  calls 0x0dfa30
0df59a  mov r12,0xe76e
0df59e  mov r13,0xe770
0df5a2  add r12,#0x53a
0df5a6  addc r13,#0x0
0df5a8  mov r14,#0xc948
0df5ac  mov r15,#0x1
0df5ae  calls 0x0dfa30
0df5b2  mov r12,0xe76e
0df5b6  mov r13,0xe770
0df5ba  add r12,#0x53b
0df5be  addc r13,#0x0
0df5c0  mov r14,#0xc94b
0df5c4  mov r15,#0x1
0df5c6  calls 0x0dfa30
0df5ca  mov r12,0xe76e
0df5ce  mov r13,0xe770
0df5d2  add r12,#0x53c
0df5d6  addc r13,#0x0
0df5d8  mov r14,#0xc949
0df5dc  mov r15,#0x1
0df5de  calls 0x0dfa30
0df5e2  mov r12,0xe76e
0df5e6  mov r13,0xe770
0df5ea  add r12,#0x53d
0df5ee  addc r13,#0x0
0df5f0  mov r14,#0xc94c
0df5f4  mov r15,#0x1
0df5f6  calls 0x0dfa30
0df5fa  mov r12,0xe76e
0df5fe  mov r13,0xe770
0df602  add r12,#0x53e
0df606  addc r13,#0x0
0df608  mov r14,#0xc94a
0df60c  mov r15,#0x1
0df60e  calls 0x0dfa30
0df612  mov r12,0xe76e
0df616  mov r13,0xe770
0df61a  add r12,#0x53f
0df61e  addc r13,#0x0
0df620  mov r14,#0xc94d
0df624  mov r15,#0x1
0df626  calls 0x0dfa30
0df62a  rets
*/
