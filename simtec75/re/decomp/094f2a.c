// io_odrvA_cfg_check2 @ 094f2a  (190 bytes)

/* Compares two more configuration bytes read back from chip A with the expected F92E and ORs the
   differences into F912. Nothing reads F912; like 094e96 it only runs at start-up (094404) */

ushort io_odrvA_cfg_check2(ushort param_1,ushort param_2)

{
  byte bVar1;
  byte bVar2;
  
  bVar1 = (byte)param_1;
  bVar2 = (byte)param_2;
  return ((short)(param_2 & 0x80) >> 1 | (short)(param_2 & 0x40) >> 2 | (short)(param_2 & 0x20) >> 3
          | (short)(param_2 & 0x10) >> 4 |
          ((short)(param_1 & 0x80) >> 1 | (short)(param_1 & 0x40) >> 2 |
           (short)(param_1 & 0x20) >> 3 | (short)(param_1 & 0x10) >> 4) << 8 |
         (ushort)(byte)((bVar2 & 8) << 3 | (bVar2 & 4) << 2 | (bVar2 & 2) << 1 | bVar2 & 1) << 1 |
         (ushort)(byte)((bVar1 & 8) << 3 | (bVar1 & 4) << 2 | (bVar1 & 2) << 1 | bVar1 & 1) << 9) ^
         DAT_00f92e;
}


/* ---- disassembly ----
094f2a  mov [-r0],r6
094f2c  mov r1,r13
094f2e  mov r2,r12
094f30  movb RL3,RL2
094f32  andb RL3,#0x8
094f36  movbz r3,RL3
094f38  shl r3,#0x3
094f3a  movb RL4,RL2
094f3c  andb RL4,#0x4
094f3e  movbz r4,RL4
094f40  shl r4,#0x2
094f42  orb RL3,RL4
094f44  movb RL4,RL2
094f46  andb RL4,#0x2
094f48  movbz r4,RL4
094f4a  shl r4,#0x1
094f4c  orb RL3,RL4
094f4e  movb RL4,RL2
094f50  andb RL4,#0x1
094f52  orb RL3,RL4
094f54  movb RL4,RL2
094f56  and r4,#0x80
094f5a  ashr r4,#0x1
094f5c  movb RL5,RL2
094f5e  and r5,#0x40
094f62  ashr r5,#0x2
094f64  or r4,r5
094f66  movb RL5,RL2
094f68  and r5,#0x20
094f6c  ashr r5,#0x3
094f6e  or r4,r5
094f70  and r2,#0x10
094f74  ashr r2,#0x4
094f76  or r4,r2
094f78  movb RL2,RL4
094f7a  movb RL6,RL1
094f7c  andb RL6,#0x8
094f80  movbz r6,RL6
094f82  shl r6,#0x3
094f84  movb RL4,RL1
094f86  andb RL4,#0x4
094f88  movbz r4,RL4
094f8a  shl r4,#0x2
094f8c  orb RL6,RL4
094f8e  movb RL4,RL1
094f90  andb RL4,#0x2
094f92  movbz r4,RL4
094f94  shl r4,#0x1
094f96  orb RL6,RL4
094f98  movb RL4,RL1
094f9a  andb RL4,#0x1
094f9c  orb RL6,RL4
094f9e  movb RL4,RL1
094fa0  and r4,#0x80
094fa4  ashr r4,#0x1
094fa6  movb RL5,RL1
094fa8  and r5,#0x40
094fac  ashr r5,#0x2
094fae  or r4,r5
094fb0  movb RL5,RL1
094fb2  and r5,#0x20
094fb6  ashr r5,#0x3
094fb8  or r4,r5
094fba  and r1,#0x10
094fbe  ashr r1,#0x4
094fc0  or r4,r1
094fc2  movb RL1,RL4
094fc4  movbz r12,RL2
094fc6  shl r12,#0x8
094fc8  movbz r4,RL1
094fca  or r4,r12
094fcc  and r4,#0x5555
094fd0  movbz r12,RL6
094fd2  shl r12,#0x1
094fd4  movbz r13,RL3
094fd6  shl r13,#0x9
094fd8  or r12,r13
094fda  and r12,#0xaaaa
094fde  or r4,r12
094fe0  xor r4,0xf92e
094fe4  mov r6,[r0+]
094fe6  rets
*/
