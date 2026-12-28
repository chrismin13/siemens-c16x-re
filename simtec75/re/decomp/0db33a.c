// diag_devctl_ign_test @ 0db33a  (344 bytes)

/* The spark test of $AE 21: once a second (timer F672) one 1.7 ms pulse (0x13E) to each chosen
   coil. Only with the engine at rest (F3BE = 5; otherwise it asks for test mode CE0C.6 and waits);
   engine turning = E3 03 00 and all tests end. Stores nothing */

ushort diag_devctl_ign_test(void)

{
  ushort uVar1;
  undefined4 uVar2;
  
  uVar2 = lib_bitset_u32(0,0,1);
  DAT_00d0f8 = (ushort)((uint)uVar2 >> 0x10);
  DAT_00d0f6 = (ushort)uVar2;
  uVar1 = DAT_00d0f6 & DAT_00d352 | DAT_00d0f8 & DAT_00d354;
  if (uVar1 == 0) {
    uVar2 = lib_bitset_u32(0,0,2);
    DAT_00d0f8 = (ushort)((uint)uVar2 >> 0x10);
    DAT_00d0f6 = (ushort)uVar2;
    uVar1 = DAT_00d0f6 & DAT_00d352 | DAT_00d0f8 & DAT_00d354;
    if (uVar1 == 0) {
      uVar2 = lib_bitset_u32(0,0,3);
      DAT_00d0f8 = (ushort)((uint)uVar2 >> 0x10);
      DAT_00d0f6 = (ushort)uVar2;
      uVar1 = DAT_00d0f6 & DAT_00d352 | DAT_00d0f8 & DAT_00d354;
      if (uVar1 == 0) {
        uVar2 = lib_bitset_u32(0,0,5);
        uVar1 = (ushort)uVar2 & DAT_00d352 | (ushort)((uint)uVar2 >> 0x10) & DAT_00d354;
        if (uVar1 == 0) {
          uVar1 = 0;
          goto LAB_0db490;
        }
      }
    }
  }
  DAT_00d0f8 = (ushort)((uint)uVar2 >> 0x10);
  DAT_00d0f6 = (ushort)uVar2;
  if ((bRam091845 & v_eng_flags) != 0) {
    DAT_00f672 = 1;
    if (v_crk_sync_state != '\x05') {
      v_sys_mode = v_sys_mode | 0x40;
      return uVar1;
    }
    uVar2 = lib_bitset_u32(0,0,1);
    DAT_00d0f8 = (ushort)((uint)uVar2 >> 0x10);
    DAT_00d0f6 = (ushort)uVar2;
    if ((DAT_00d0f6 & DAT_00d352) != 0 || (DAT_00d0f8 & DAT_00d354) != 0) {
      uVar1 = ign_test_pulse(0,0x13e);
      return uVar1;
    }
    uVar2 = lib_bitset_u32(0,0,2);
    DAT_00d0f8 = (ushort)((uint)uVar2 >> 0x10);
    DAT_00d0f6 = (ushort)uVar2;
    if ((DAT_00d0f6 & DAT_00d352) != 0 || (DAT_00d0f8 & DAT_00d354) != 0) {
      uVar1 = ign_test_pulse(3,0x13e);
      return uVar1;
    }
    uVar2 = lib_bitset_u32(0,0,3);
    DAT_00d0f8 = (ushort)((uint)uVar2 >> 0x10);
    DAT_00d0f6 = (ushort)uVar2;
    if ((DAT_00d0f6 & DAT_00d352) != 0 || (DAT_00d0f8 & DAT_00d354) != 0) {
      uVar1 = ign_test_pulse(1,0x13e);
      return uVar1;
    }
    uVar2 = lib_bitset_u32(0,0,5);
    DAT_00d0f8 = (ushort)((uint)uVar2 >> 0x10);
    DAT_00d0f6 = (ushort)uVar2;
    if ((DAT_00d0f6 & DAT_00d352) != 0 || (DAT_00d0f8 & DAT_00d354) != 0) {
      uVar1 = ign_test_pulse(2,0x13e);
      return uVar1;
    }
  }
  DAT_00d0f8 = (ushort)((uint)uVar2 >> 0x10);
  DAT_00d0f6 = (ushort)uVar2;
  DAT_00d0cd = 3;
  DAT_00d0ce = 0;
  uVar1 = diag_devctl_abort_e3();
  uVar2 = CONCAT22(DAT_00d0f8,DAT_00d0f6);
LAB_0db490:
  DAT_00d0f8 = (ushort)((uint)uVar2 >> 0x10);
  DAT_00d0f6 = (ushort)uVar2;
  return uVar1;
}


/* ---- disassembly ----
0db33a  mov r12,#0x0
0db33c  mov r13,#0x0
0db33e  mov r14,#0x1
0db340  calls 0x0ae07a
0db344  mov 0xd0f6,r4
0db348  mov 0xd0f8,r5
0db34c  and r4,0xd352
0db350  and r5,0xd354
0db354  or r4,r5
0db356  jmpr cc_NE,0x0db3b4
0db358  mov r12,#0x0
0db35a  mov r13,#0x0
0db35c  mov r14,#0x2
0db35e  calls 0x0ae07a
0db362  mov 0xd0f6,r4
0db366  mov 0xd0f8,r5
0db36a  and r4,0xd352
0db36e  and r5,0xd354
0db372  or r4,r5
0db374  jmpr cc_NE,0x0db3b4
0db376  mov r12,#0x0
0db378  mov r13,#0x0
0db37a  mov r14,#0x3
0db37c  calls 0x0ae07a
0db380  mov 0xd0f6,r4
0db384  mov 0xd0f8,r5
0db388  and r4,0xd352
0db38c  and r5,0xd354
0db390  or r4,r5
0db392  jmpr cc_NE,0x0db3b4
0db394  mov r12,#0x0
0db396  mov r13,#0x0
0db398  mov r14,#0x5
0db39a  calls 0x0ae07a
0db39e  mov 0xd0f6,r4
0db3a2  mov 0xd0f8,r5
0db3a6  and r4,0xd352
0db3aa  and r5,0xd354
0db3ae  or r4,r5
0db3b0  jmpa cc_EQ,0x0db490
0db3b4  LAB_0db3b4: movbz r12,0x9845
0db3b8  and r12,0xfdbe
0db3bc  jmpa cc_EQ,0x0db482
0db3c0  mov r12,#0x1
0db3c2  mov 0xf672,r12
0db3c6  movb RL1,0xf3be
0db3ca  cmpb RL1,#0x5
0db3cc  jmpa cc_NE,0x0db478
0db3d0  mov r12,#0x0
0db3d2  mov r13,#0x0
0db3d4  mov r14,#0x1
0db3d6  calls 0x0ae07a
0db3da  mov 0xd0f6,r4
0db3de  mov 0xd0f8,r5
0db3e2  and r4,0xd352
0db3e6  and r5,0xd354
0db3ea  or r4,r5
0db3ec  jmpr cc_EQ,0x0db3fa
0db3ee  mov r12,#0x0
0db3f0  mov r13,#0x13e
0db3f4  calls 0x095d32
0db3f8  rets
0db3fa  LAB_0db3fa: mov r12,#0x0
0db3fc  mov r13,#0x0
0db3fe  mov r14,#0x2
0db400  calls 0x0ae07a
0db404  mov 0xd0f6,r4
0db408  mov 0xd0f8,r5
0db40c  and r4,0xd352
0db410  and r5,0xd354
0db414  or r4,r5
0db416  jmpr cc_EQ,0x0db424
0db418  mov r12,#0x3
0db41a  mov r13,#0x13e
0db41e  calls 0x095d32
0db422  rets
0db424  LAB_0db424: mov r12,#0x0
0db426  mov r13,#0x0
0db428  mov r14,#0x3
0db42a  calls 0x0ae07a
0db42e  mov 0xd0f6,r4
0db432  mov 0xd0f8,r5
0db436  and r4,0xd352
0db43a  and r5,0xd354
0db43e  or r4,r5
0db440  jmpr cc_EQ,0x0db44e
0db442  mov r12,#0x1
0db444  mov r13,#0x13e
0db448  calls 0x095d32
0db44c  rets
0db44e  LAB_0db44e: mov r12,#0x0
0db450  mov r13,#0x0
0db452  mov r14,#0x5
0db454  calls 0x0ae07a
0db458  mov 0xd0f6,r4
0db45c  mov 0xd0f8,r5
0db460  and r4,0xd352
0db464  and r5,0xd354
0db468  or r4,r5
0db46a  jmpr cc_EQ,0x0db482
0db46c  mov r12,#0x2
0db46e  mov r13,#0x13e
0db472  calls 0x095d32
0db476  rets
0db478  LAB_0db478: movb RL1,#0x40
0db47c  orb 0xce0c,RL1
0db480  rets
0db482  LAB_0db482: movb RL1,#0x3
0db484  movb 0xd0cd,RL1
0db488  movb 0xd0ce,0xff1c
0db48c  calls 0x0ae094
0db490  LAB_0db490: rets
*/
