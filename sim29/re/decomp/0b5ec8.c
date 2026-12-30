// imm_rand32 @ 0b5ec8  (106 bytes)

/* Generate 32-bit pseudo-random word combining 0b5f32, timer T1, ADC 0xD4FC, 0xF916, and 0xE799 */

undefined4 imm_rand32(void)

{
  ushort uVar1;
  char cVar2;
  short sVar3;
  byte bVar4;
  byte bVar5;
  ushort uVar6;
  
  imm_prng_step();
  uVar1 = v_imm_prng_state;
  sVar3 = v_imm_prng_state;
  uVar1 = uVar1 >> 8 | sVar3 << 8;
  uVar6 = T1;
  cVar2 = DAT_00d4fc._0_1_;
  bVar5 = DAT_00f916._0_1_;
  bVar4 = v_nvm_warm_restore_cnt;
  return CONCAT22((uVar6 | (ushort)(byte)(cVar2 << 4 | bVar5 & 0xf) << 8) +
                  (ushort)CARRY2(uVar1,(ushort)bVar4),uVar1 + bVar4);
}


/* ---- disassembly ----
0b5ec8  mov [-r0],r9
0b5eca  mov [-r0],r8
0b5ecc  mov [-r0],r6
0b5ece  calls 0x0b5f32
0b5ed2  mov r4,0xd7ca
0b5ed6  shr r4,#0x8
0b5ed8  movbz r8,RL4
0b5eda  mov r9,#0x0
0b5edc  mov r4,0xd7ca
0b5ee0  shl r4,#0x8
0b5ee2  mov r5,#0x0
0b5ee4  or r8,r4
0b5ee6  or r9,r5
0b5ee8  mov r4,0xfe52
0b5eec  mov r5,r4
0b5eee  mov r4,0xff1c
0b5ef2  or r8,r4
0b5ef4  or r9,r5
0b5ef6  movb RL6,0xd4fc
0b5efa  andb RL6,#0xf
0b5efe  movbz r6,RL6
0b5f00  shl r6,#0x4
0b5f02  movb RL4,0xf916
0b5f06  andb RL4,#0xf
0b5f0a  orb RL6,RL4
0b5f0c  movbz r4,RL6
0b5f0e  mov r5,#0x0
0b5f10  mov r5,r4
0b5f12  shl r5,#0x8
0b5f14  mov r4,0xff1c
0b5f18  or r8,r4
0b5f1a  or r9,r5
0b5f1c  movbz r4,0xe799
0b5f20  mov r5,#0x0
0b5f22  add r8,r4
0b5f24  addc r9,r5
0b5f26  mov r4,r8
0b5f28  mov r5,r9
0b5f2a  mov r6,[r0+]
0b5f2c  mov r8,[r0+]
0b5f2e  mov r9,[r0+]
0b5f30  rets
*/
