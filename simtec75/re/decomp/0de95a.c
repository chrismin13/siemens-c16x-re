// nvm_store_counters @ 0de95a  (240 bytes)

/* write the triple-stored counters to adaptive +0xB8..+0xCB: fault-event 0xD1F6 as three words
   (+0xB8/+0xBA/+0xBC), 32-bit odometer 0xE6A6/0xE6A8 as three longs (+0xBE/+0xC2/+0xC6), MIL
   distance 0xE6AA (+0xCA), via nvm_flash_write (0dfa30). From nvm_store_all (0df7d4) */

void nvm_store_counters(void)

{
  undefined1 local_6 [2];
  undefined1 local_4 [4];
  
  nvm_flash_write(v_nvm_blk_base + 0xb8,v_nvm_blk_base_hi + (ushort)(0xff47 < v_nvm_blk_base),
                  local_6,2);
  nvm_flash_write(v_nvm_blk_base + 0xba,v_nvm_blk_base_hi + (ushort)(0xff45 < v_nvm_blk_base),
                  local_6,2);
  nvm_flash_write(v_nvm_blk_base + 0xbc,v_nvm_blk_base_hi + (ushort)(0xff43 < v_nvm_blk_base),
                  local_6,2);
  nvm_flash_write(v_nvm_blk_base + 0xbe,v_nvm_blk_base_hi + (ushort)(0xff41 < v_nvm_blk_base),
                  local_4,4);
  nvm_flash_write(v_nvm_blk_base + 0xc2,v_nvm_blk_base_hi + (ushort)(0xff3d < v_nvm_blk_base),
                  local_4,4);
  nvm_flash_write(v_nvm_blk_base + 0xc6,v_nvm_blk_base_hi + (ushort)(0xff39 < v_nvm_blk_base),
                  local_4,4);
  nvm_flash_write(v_nvm_blk_base + 0xca,v_nvm_blk_base_hi + (ushort)(0xff35 < v_nvm_blk_base),0xe6aa
                  ,2);
  return;
}


/* ---- disassembly ----
0de95a  sub r0,#0x6
0de95c  mov [r0],0xd1f6
0de960  mov r12,0xe76e
0de964  mov r13,0xe770
0de968  add r12,#0xb8
0de96c  addc r13,#0x0
0de96e  mov r14,r0
0de970  mov r15,#0x2
0de972  calls 0x0dfa30
0de976  mov r12,[r0]
0de978  add r12,#0x1
0de97a  mov [r0],r12
0de97c  mov r12,0xe76e
0de980  mov r13,0xe770
0de984  add r12,#0xba
0de988  addc r13,#0x0
0de98a  mov r14,r0
0de98c  mov r15,#0x2
0de98e  calls 0x0dfa30
0de992  mov r12,[r0]
0de994  add r12,#0x1
0de996  mov [r0],r12
0de998  mov r12,0xe76e
0de99c  mov r13,0xe770
0de9a0  add r12,#0xbc
0de9a4  addc r13,#0x0
0de9a6  mov r14,r0
0de9a8  mov r15,#0x2
0de9aa  calls 0x0dfa30
0de9ae  mov r12,0xe6a6
0de9b2  mov r13,0xe6a8
0de9b6  mov [r0+#0x2],r12
0de9ba  mov [r0+#0x4],r13
0de9be  mov r12,0xe76e
0de9c2  mov r13,0xe770
0de9c6  add r12,#0xbe
0de9ca  addc r13,#0x0
0de9cc  mov r14,#0x2
0de9ce  add r14,r0
0de9d0  mov r15,#0x4
0de9d2  calls 0x0dfa30
0de9d6  mov r12,[r0+#0x2]
0de9da  mov r13,[r0+#0x4]
0de9de  add r12,#0x1
0de9e0  addc r13,#0x0
0de9e2  mov [r0+#0x2],r12
0de9e6  mov [r0+#0x4],r13
0de9ea  mov r12,0xe76e
0de9ee  mov r13,0xe770
0de9f2  add r12,#0xc2
0de9f6  addc r13,#0x0
0de9f8  mov r14,#0x2
0de9fa  add r14,r0
0de9fc  mov r15,#0x4
0de9fe  calls 0x0dfa30
0dea02  mov r12,[r0+#0x2]
0dea06  mov r13,[r0+#0x4]
0dea0a  add r12,#0x1
0dea0c  addc r13,#0x0
0dea0e  mov [r0+#0x2],r12
0dea12  mov [r0+#0x4],r13
0dea16  mov r12,0xe76e
0dea1a  mov r13,0xe770
0dea1e  add r12,#0xc6
0dea22  addc r13,#0x0
0dea24  mov r14,#0x2
0dea26  add r14,r0
0dea28  mov r15,#0x4
0dea2a  calls 0x0dfa30
0dea2e  mov r12,0xe76e
0dea32  mov r13,0xe770
0dea36  add r12,#0xca
0dea3a  addc r13,#0x0
0dea3c  mov r14,#0xe6aa
0dea40  mov r15,#0x2
0dea42  calls 0x0dfa30
0dea46  add r0,#0x6
0dea48  rets
*/
