// nvm_vin_read @ 0b841e  (108 bytes)

/* reads the 17-byte VIN from adaptive block +0xA6 into 0xC8A2[17] (via base 0xE76E or newest slot
   0xF68E on id mismatch, 0x0b8444); sets 0xFD48.6 if any byte != 0xFF (VIN programmed), 0xFF-fills
   0xC8A2 when no valid block. Called from nvm_app_restore_all (0dcc36) */

void nvm_vin_read(void)

{
  ushort uVar1;
  ushort uVar2;
  ushort uVar3;
  
  DAT_00fd48 = DAT_00fd48 & 0xffbf;
  if ((v_nvm_flags & 0x10) != 0) {
    uVar2 = v_nvm_blk_base;
    uVar3 = v_nvm_blk_base_hi;
    if ((v_nvm_flags & 0x40) != 0) {
      uVar2 = v_nvm_slot_ptr | v_nvm_slot_page << 0xe;
      uVar3 = v_nvm_slot_page >> 2;
    }
    uVar1 = 0;
    do {
      *(undefined1 *)((uint3)(uVar1 + 0xc8a2 & 0x3fff) + 0x70000) =
           *(undefined1 *)
            ((uint3)(uVar2 + 0xa6 + uVar1) +
            (uint3)(uVar3 + (0xff59 < uVar2) + (ushort)CARRY2(uVar2 + 0xa6,uVar1)) * 0x10000);
      if (*(char *)((uint3)(uVar1 + 0xc8a2 & 0x3fff) + 0x70000) != -1) {
        DAT_00fd48 = DAT_00fd48 | 0x40;
      }
      uVar1 = uVar1 + 1;
    } while (uVar1 < 0x11);
    return;
  }
  uVar2 = 0;
  do {
    (&v_vin)[uVar2] = 0xff;
    uVar2 = uVar2 + 1;
  } while (uVar2 < 0x11);
  return;
}


/* ---- disassembly ----
0b841e  bclr 0xfd48.0x6
0b8420  jnb 0xfd84.0x4,0x0b8476
0b8424  jnb 0xfd84.0x6,0x0b843a
0b8428  mov r13,0xf68e
0b842c  mov r14,0xf690
0b8430  mov r12,r14
0b8432  shl r12,#0xe
0b8434  or r13,r12
0b8436  shr r14,#0x2
0b8438  jmpr cc_UC,0x0b8442
0b843a  LAB_0b843a: mov r13,0xe76e
0b843e  mov r14,0xe770
0b8442  LAB_0b8442: mov r12,#0x0
0b8444  LAB_0b8444: mov r1,r13
0b8446  mov r2,r14
0b8448  add r1,#0xa6
0b844c  addc r2,#0x0
0b844e  mov r3,r12
0b8450  mov r4,#0x0
0b8452  add r1,r3
0b8454  addc r2,r4
0b8456  exts r2, #0x1
0b8458  movb RL1,[r1]
0b845a  mov r15,#0xc8a2
0b845e  add r15,r12
0b8460  movb [r15],RL1
0b8462  movb RL1,[r15]
0b8464  cmpb RL1,#0xff
0b8468  jmpr cc_EQ,0x0b846c
0b846a  bset 0xfd48.0x6
0b846c  LAB_0b846c: add r12,#0x1
0b846e  cmp r12,#0x11
0b8472  jmpr cc_C,0x0b8444
0b8474  rets
0b8476  LAB_0b8476: mov r12,#0x0
0b8478  LAB_0b8478: movb RL1,0xff1e
0b847c  movb [r12+#0xc8a2],RL1
0b8480  add r12,#0x1
0b8482  cmp r12,#0x11
0b8486  jmpr cc_C,0x0b8478
0b8488  rets
*/
