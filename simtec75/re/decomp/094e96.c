// io_odrvA_cfg_check1 @ 094e96  (148 bytes)

/* Compares three configuration bytes read back from chip A with the expected F92A/F92C and ORs the
   differences into F910. Nothing reads F910. Its cyclic call can never be reached (CDCA is only
   0x40 and CDC7 only 0, 09466c), so it has an effect only once, at start-up (094404) */

ushort io_odrvA_cfg_check1(ushort param_1,ushort param_2,ushort param_3)

{
  byte bVar1;
  
  bVar1 = (byte)param_3;
  return ((short)(param_3 & 0x80) >> 1 | (short)(param_3 & 0x40) >> 2 | (short)(param_3 & 0x20) >> 3
          | (short)(param_3 & 0x10) >> 4 | (param_2 & 0x55) << 8 |
         (ushort)(byte)((bVar1 & 8) << 3 | (bVar1 & 4) << 2 | (bVar1 & 2) << 1 | bVar1 & 1) << 1 |
         (param_1 & 0x55) << 9) ^ DAT_00f92a |
         ((param_2 & 0xaa) << 7 | (param_1 & 0xaa) << 8) ^ DAT_00f92c;
}


/* ---- disassembly ----
094e96  mov r1,r14
094e98  mov r2,r13
094e9a  movb RL3,RL1
094e9c  andb RL3,#0x8
094ea0  movbz r3,RL3
094ea2  shl r3,#0x3
094ea4  movb RL4,RL1
094ea6  andb RL4,#0x4
094ea8  movbz r4,RL4
094eaa  shl r4,#0x2
094eac  orb RL3,RL4
094eae  movb RL4,RL1
094eb0  andb RL4,#0x2
094eb2  movbz r4,RL4
094eb4  shl r4,#0x1
094eb6  orb RL3,RL4
094eb8  movb RL4,RL1
094eba  andb RL4,#0x1
094ebc  orb RL3,RL4
094ebe  movb RL4,RL1
094ec0  and r4,#0x80
094ec4  ashr r4,#0x1
094ec6  movb RL5,RL1
094ec8  and r5,#0x40
094ecc  ashr r5,#0x2
094ece  or r4,r5
094ed0  movb RL5,RL1
094ed2  and r5,#0x20
094ed6  ashr r5,#0x3
094ed8  or r4,r5
094eda  and r1,#0x10
094ede  ashr r1,#0x4
094ee0  or r4,r1
094ee2  movb RL1,RL4
094ee4  movbz r14,RL2
094ee6  shl r14,#0x8
094ee8  movbz r13,RL1
094eea  or r13,r14
094eec  and r13,#0x5555
094ef0  movbz r14,RL3
094ef2  shl r14,#0x1
094ef4  mov r1,r12
094ef6  movbz r15,RL1
094ef8  shl r15,#0x9
094efa  or r14,r15
094efc  and r14,#0xaaaa
094f00  or r13,r14
094f02  movbz r14,RL2
094f04  shl r14,#0x7
094f06  and r14,#0x5555
094f0a  mov r1,r12
094f0c  movbz r15,RL1
094f0e  shl r15,#0x8
094f10  and r15,#0xaaaa
094f14  or r14,r15
094f16  mov r12,r14
094f18  mov r14,0xf92a
094f1c  xor r13,r14
094f1e  mov r14,0xf92c
094f22  xor r12,r14
094f24  mov r4,r13
094f26  or r4,r12
094f28  rets
*/
