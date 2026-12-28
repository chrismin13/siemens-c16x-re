// cru_status_devctl @ 0b3926  (144 bytes)

/* sets 0xCB7F (0 off, 1 controlling, 2 driver override pedal>=cruise and pedal!=0, 3 FD6E.2 L2
   pre-limiter active); handles $AE device control bit 2 -> FD3C.10 */

ushort cru_status_devctl(void)

{
  ushort uVar1;
  undefined4 uVar2;
  
  if ((v_cru_flags & 0x4000) == 0) {
    v_cru_status = 0;
  }
  else if ((v_tq_flags2 & 4) == 0) {
    if ((v_pedal_demand < v_cru_demand) || (v_pedal_demand == 0)) {
      v_cru_status = 1;
    }
    else {
      v_cru_status = 2;
    }
  }
  else {
    v_cru_status = 3;
  }
  uVar2 = lib_bitset_u32(0,0,2);
  DAT_00d0f8 = (ushort)((uint)uVar2 >> 0x10);
  DAT_00d0f6 = (ushort)uVar2;
  if ((DAT_00d0f6 & DAT_00d34a) == 0 && (DAT_00d0f8 & DAT_00d34c) == 0) {
    uVar1 = 0;
  }
  else {
    if ((bRam0917b9 & v_eng_flags) != 0) {
      uVar2 = lib_bitset_u32(0,0,2);
      DAT_00d0f8 = (ushort)((uint)uVar2 >> 0x10);
      DAT_00d0f6 = (ushort)uVar2;
      uVar1 = (ushort)uVar2 & DAT_00d34e | DAT_00d0f8 & DAT_00d350;
      if (uVar1 != 0) {
        v_cru_flags = v_cru_flags | 0x400;
        return uVar1;
      }
      v_cru_flags = v_cru_flags & 0xfbff;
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
0b3926  jb 0xfd3c.0xe,0x0b3930
0b392a  movb 0xcb7f,0xff1c
0b392e  jmpr cc_UC,0x0b3958
0b3930  LAB_0b3930: jnb 0xfd6e.0x2,0x0b393c
0b3934  movb RL1,#0x3
0b3936  movb 0xcb7f,RL1
0b393a  jmpr cc_UC,0x0b3958
0b393c  LAB_0b393c: mov r12,0xe4be
0b3940  cmp r12,0xd18e
0b3944  jmpr cc_C,0x0b3952
0b3946  cmp r12,#0x0
0b3948  jmpr cc_EQ,0x0b3952
0b394a  movb RL1,#0x2
0b394c  movb 0xcb7f,RL1
0b3950  jmpr cc_UC,0x0b3958
0b3952  LAB_0b3952: movb RL1,#0x1
0b3954  movb 0xcb7f,RL1
0b3958  LAB_0b3958: mov r12,#0x0
0b395a  mov r13,#0x0
0b395c  mov r14,#0x2
0b395e  calls 0x0ae07a
0b3962  mov 0xd0f6,r4
0b3966  mov 0xd0f8,r5
0b396a  and r4,0xd34a
0b396e  and r5,0xd34c
0b3972  or r4,r5
0b3974  jmpr cc_EQ,0x0b39b4
0b3976  movbz r12,0x97b9
0b397a  and r12,0xfdbe
0b397e  jmpr cc_EQ,0x0b39a6
0b3980  mov r12,#0x0
0b3982  mov r13,#0x0
0b3984  mov r14,#0x2
0b3986  calls 0x0ae07a
0b398a  mov 0xd0f6,r4
0b398e  mov 0xd0f8,r5
0b3992  and r4,0xd34e
0b3996  and r5,0xd350
0b399a  or r4,r5
0b399c  jmpr cc_EQ,0x0b39a2
0b399e  bset 0xfd3c.0xa
0b39a0  rets
0b39a2  LAB_0b39a2: bclr 0xfd3c.0xa
0b39a4  rets
0b39a6  LAB_0b39a6: movb 0xd0cd,0xff1c
0b39aa  movb RL1,#0x3
0b39ac  movb 0xd0ce,RL1
0b39b0  calls 0x0ae094
0b39b4  LAB_0b39b4: rets
*/
