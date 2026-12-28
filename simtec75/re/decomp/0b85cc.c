// nvm_tyre_read @ 0b85cc  (92 bytes)

/* reads tyre rolling-circumference byte from adaptive block +0xD2 into 0xC8B3, validated against
   its complement at +0xD3 (0x0b8608); sets 0xFD48.7 when valid, else 0xC8B3 = 0xFF. Then
   drv_speed_scaling (0b8628). From nvm_app_restore_all (0dcc36) */

void nvm_tyre_read(void)

{
  ushort uVar1;
  ushort uVar2;
  
  DAT_00fd48 = DAT_00fd48 & 0xff7f;
  if ((v_nvm_flags & 0x10) != 0) {
    uVar1 = v_nvm_blk_base;
    uVar2 = v_nvm_blk_base_hi;
    if ((v_nvm_flags & 0x40) != 0) {
      uVar1 = v_nvm_slot_ptr | v_nvm_slot_page << 0xe;
      uVar2 = v_nvm_slot_page >> 2;
    }
    v_tyre_circ_cm = *(byte *)((uint3)(uVar1 + 0xd2) + (uint3)(uVar2 + (0xff2d < uVar1)) * 0x10000);
    if ((v_tyre_circ_cm != 0xff) &&
       (*(byte *)((uint3)(uVar1 + 0xd3) + (uint3)(uVar2 + (0xff2c < uVar1)) * 0x10000) ==
        (byte)~v_tyre_circ_cm)) {
      DAT_00fd48 = DAT_00fd48 | 0x80;
    }
  }
  if ((DAT_00fd48 & 0x80) == 0) {
    v_tyre_circ_cm = 0xff;
  }
  drv_speed_scaling();
  return;
}


/* ---- disassembly ----
0b85cc  bclr 0xfd48.0x7
0b85ce  jnb 0xfd84.0x4,0x0b861a
0b85d2  jnb 0xfd84.0x6,0x0b85e8
0b85d6  mov r12,0xf68e
0b85da  mov r13,0xf690
0b85de  mov r14,r13
0b85e0  shl r14,#0xe
0b85e2  or r12,r14
0b85e4  shr r13,#0x2
0b85e6  jmpr cc_UC,0x0b85f0
0b85e8  LAB_0b85e8: mov r12,0xe76e
0b85ec  mov r13,0xe770
0b85f0  LAB_0b85f0: mov r14,r12
0b85f2  mov r15,r13
0b85f4  add r14,#0xd2
0b85f8  addc r15,#0x0
0b85fa  exts r15, #0x1
0b85fc  movb RL1,[r14]
0b85fe  movb 0xc8b3,RL1
0b8602  cmpb RL1,#0xff
0b8606  jmpr cc_EQ,0x0b861a
0b8608  add r12,#0xd3
0b860c  addc r13,#0x0
0b860e  exts r13, #0x1
0b8610  movb RL2,[r12]
0b8612  cplb RL1
0b8614  cmpb RL2,RL1
0b8616  jmpr cc_NE,0x0b861a
0b8618  bset 0xfd48.0x7
0b861a  LAB_0b861a: jb 0xfd48.0x7,0x0b8622
0b861e  movb 0xc8b3,0xff1e
0b8622  LAB_0b8622: calls 0x0b8628
0b8626  rets
*/
