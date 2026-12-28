// evap_purge_devctl @ 0b2ee2  (168 bytes)

/* Task 0x14, every 100 ms (pointer 92f48): the tester commands for the purge valve. $AE 16 or 10
   bit 12 = fully open or shut (only with the engine stopped or in factory mode, mask 9181d), bit 15
   = a duty value (only at idle or in factory mode, mask 918d1), else NRC E3. Result in 0xC7BA with
   FD3A.14 set, used at 0ac68c */

ushort evap_purge_devctl(void)

{
  ushort uVar1;
  undefined4 uVar2;
  
  v_drv_misc_flags = v_drv_misc_flags & 0xbfff;
  uVar2 = lib_bitset_u32(0,0,0xc);
  DAT_00d0f8 = (ushort)((uint)uVar2 >> 0x10);
  DAT_00d0f6 = (ushort)uVar2;
  if ((DAT_00d0f6 & DAT_00d34a) != 0 || (DAT_00d0f8 & DAT_00d34c) != 0) {
    if ((bRam09181d & v_eng_flags) == 0) {
      DAT_00d0cd = 3;
      DAT_00d0ce = 0;
      diag_devctl_abort_e3(0);
      uVar2 = CONCAT22(DAT_00d0f8,DAT_00d0f6);
    }
    else {
      v_drv_misc_flags = v_drv_misc_flags | 0x4000;
      uVar2 = lib_bitset_u32(0,0,0xc);
      if (((ushort)uVar2 & DAT_00d34e) == 0 && ((ushort)((uint)uVar2 >> 0x10) & DAT_00d350) == 0) {
        v_purge_devctl_duty = 0;
      }
      else {
        v_purge_devctl_duty = 0xff;
      }
    }
  }
  DAT_00d0f8 = (ushort)((uint)uVar2 >> 0x10);
  DAT_00d0f6 = (ushort)uVar2;
  uVar2 = lib_bitset_u32(0,0,0xf);
  DAT_00d0f8 = (ushort)((uint)uVar2 >> 0x10);
  DAT_00d0f6 = (ushort)uVar2;
  uVar1 = DAT_00d0f6 & DAT_00d352 | DAT_00d0f8 & DAT_00d354;
  if (uVar1 == 0) {
    uVar1 = 0;
  }
  else {
    if ((bRam0918d1 & v_eng_flags) != 0) {
      v_drv_misc_flags = v_drv_misc_flags | 0x4000;
      v_purge_devctl_duty = DAT_00c8f9;
      return uVar1;
    }
    DAT_00d0cd = 0;
    DAT_00d0ce = 3;
    uVar1 = diag_devctl_abort_e3(0);
    uVar2 = CONCAT22(DAT_00d0f8,DAT_00d0f6);
  }
  DAT_00d0f8 = (ushort)((uint)uVar2 >> 0x10);
  DAT_00d0f6 = (ushort)uVar2;
  return uVar1;
}


/* ---- disassembly ----
0b2ee2  bclr 0xfd3a.0xe
0b2ee4  mov r12,#0x0
0b2ee6  mov r13,#0x0
0b2ee8  mov r14,#0xc
0b2eea  calls 0x0ae07a
0b2eee  mov 0xd0f6,r4
0b2ef2  mov 0xd0f8,r5
0b2ef6  and r4,0xd34a
0b2efa  and r5,0xd34c
0b2efe  or r4,r5
0b2f00  jmpr cc_EQ,0x0b2f46
0b2f02  movbz r12,0x981d
0b2f06  and r12,0xfdbe
0b2f0a  jmpr cc_EQ,0x0b2f38
0b2f0c  bset 0xfd3a.0xe
0b2f0e  mov r12,#0x0
0b2f10  mov r13,#0x0
0b2f12  mov r14,#0xc
0b2f14  calls 0x0ae07a
0b2f18  mov 0xd0f6,r4
0b2f1c  mov 0xd0f8,r5
0b2f20  and r4,0xd34e
0b2f24  and r5,0xd350
0b2f28  or r4,r5
0b2f2a  jmpr cc_EQ,0x0b2f32
0b2f2c  movb 0xc7ba,0xff1e
0b2f30  jmpr cc_UC,0x0b2f46
0b2f32  LAB_0b2f32: movb 0xc7ba,0xff1c
0b2f36  jmpr cc_UC,0x0b2f46
0b2f38  LAB_0b2f38: movb RL1,#0x3
0b2f3a  movb 0xd0cd,RL1
0b2f3e  movb 0xd0ce,0xff1c
0b2f42  calls 0x0ae094
0b2f46  LAB_0b2f46: mov r12,#0x0
0b2f48  mov r13,#0x0
0b2f4a  mov r14,#0xf
0b2f4c  calls 0x0ae07a
0b2f50  mov 0xd0f6,r4
0b2f54  mov 0xd0f8,r5
0b2f58  and r4,0xd352
0b2f5c  and r5,0xd354
0b2f60  or r4,r5
0b2f62  jmpr cc_EQ,0x0b2f88
0b2f64  movbz r12,0x98d1
0b2f68  and r12,0xfdbe
0b2f6c  jmpr cc_EQ,0x0b2f7a
0b2f6e  bset 0xfd3a.0xe
0b2f70  movb RL1,0xc8f9
0b2f74  movb 0xc7ba,RL1
0b2f78  rets
0b2f7a  LAB_0b2f7a: movb 0xd0cd,0xff1c
0b2f7e  movb RL1,#0x3
0b2f80  movb 0xd0ce,RL1
0b2f84  calls 0x0ae094
0b2f88  LAB_0b2f88: rets
*/
