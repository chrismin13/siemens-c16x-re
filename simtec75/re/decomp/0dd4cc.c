// nvm_load_counters @ 0dd4cc  (268 bytes)

/* restore three triple-stored counters from the newest slot: fault-event counter 0xD1F6 (+0xB8),
   32-bit odometer 0xE6A6/0xE6A8 (+0xBE, 1/8 km), MIL-distance 0xE6AA (+0xCA). Each is
   majority-voted as (v, v+1, v+2) (0x0dd520..); 0 when no valid slot. From nvm_app_restore_all
   (0dcc36) */

short nvm_load_counters(void)

{
  ushort uVar1;
  short sVar2;
  short in_r4;
  short sVar3;
  ushort extraout_r10;
  short extraout_r10_00;
  ushort extraout_r10_01;
  short extraout_r11;
  short extraout_r11_00;
  short extraout_r11_01;
  ushort uVar4;
  ushort uVar5;
  short sVar6;
  
  if ((v_nvm_flags & 0x10) != 0) {
    uVar4 = v_nvm_blk_base;
    uVar5 = v_nvm_blk_base_hi;
    if ((v_nvm_flags & 0x40) != 0) {
      uVar4 = v_nvm_slot_ptr | v_nvm_slot_page << 0xe;
      uVar5 = v_nvm_slot_page >> 2;
    }
    DAT_00d1f6 = *(short *)((uint3)(uVar4 + 0xb8) + (uint3)(uVar5 + (0xff47 < uVar4)) * 0x10000);
    sVar6 = *(short *)((uint3)(uVar4 + 0xba) + (uint3)(uVar5 + (0xff45 < uVar4)) * 0x10000) + -1;
    sVar3 = *(short *)((uint3)(uVar4 + 0xbc) + (uint3)(uVar5 + (0xff43 < uVar4)) * 0x10000) + -2;
    if (((DAT_00d1f6 != sVar6) && (DAT_00d1f6 != sVar3)) && (DAT_00d1f6 = sVar6, sVar6 != sVar3)) {
      DAT_00d1f6 = 0;
    }
    lib_ldl_far();
    v_odometer_lo = extraout_r10;
    v_odometer_hi = extraout_r11;
    sVar3 = lib_ldl_far();
    uVar5 = extraout_r10_00 - 1;
    sVar6 = extraout_r11_00 - (ushort)(extraout_r10_00 == 0);
    if (sVar6 - v_odometer_hi != (ushort)(uVar5 < v_odometer_lo) || uVar5 != v_odometer_lo) {
      lib_ldl_far();
      uVar1 = extraout_r10_01 - 2;
      sVar2 = extraout_r11_01 - (ushort)(extraout_r10_01 < 2);
      sVar3 = (sVar2 - v_odometer_hi) - (ushort)(uVar1 < v_odometer_lo);
      if ((sVar3 != 0 || uVar1 != v_odometer_lo) &&
         (sVar3 = (sVar6 - sVar2) - (ushort)(uVar5 < uVar1), v_odometer_lo = uVar5,
         v_odometer_hi = sVar6, sVar3 != 0 || uVar5 != uVar1)) {
        v_odometer_lo = 0;
        v_odometer_hi = 0;
      }
    }
    v_mil_distance_km = *(undefined2 *)(uVar4 + 0xca);
    return sVar3;
  }
  DAT_00d1f6 = 0;
  v_odometer_lo = 0;
  v_odometer_hi = 0;
  v_mil_distance_km = 0;
  return in_r4;
}


/* ---- disassembly ----
0dd4cc  jb 0xfd84.0x4,0x0dd4d4
0dd4d0  jmpa cc_UC,0x0dd5c6
0dd4d4  LAB_0dd4d4: jnb 0xfd84.0x6,0x0dd4ea
0dd4d8  mov r12,0xf68e
0dd4dc  mov r13,0xf690
0dd4e0  mov r14,r13
0dd4e2  shl r14,#0xe
0dd4e4  or r12,r14
0dd4e6  shr r13,#0x2
0dd4e8  jmpr cc_UC,0x0dd4f2
0dd4ea  LAB_0dd4ea: mov r12,0xe76e
0dd4ee  mov r13,0xe770
0dd4f2  LAB_0dd4f2: mov r14,r12
0dd4f4  mov r1,r13
0dd4f6  add r14,#0xb8
0dd4fa  addc r1,#0x0
0dd4fc  exts r1, #0x1
0dd4fe  mov r15,[r14]
0dd500  mov r1,r12
0dd502  mov r2,r13
0dd504  add r1,#0xba
0dd508  addc r2,#0x0
0dd50a  exts r2, #0x1
0dd50c  mov r14,[r1]
0dd50e  sub r14,#0x1
0dd510  mov r2,r12
0dd512  mov r3,r13
0dd514  add r2,#0xbc
0dd518  addc r3,#0x0
0dd51a  exts r3, #0x1
0dd51c  mov r1,[r2]
0dd51e  sub r1,#0x2
0dd520  cmp r15,r14
0dd522  jmpr cc_EQ,0x0dd528
0dd524  cmp r15,r1
0dd526  jmpr cc_NE,0x0dd52e
0dd528  LAB_0dd528: mov 0xd1f6,r15
0dd52c  jmpr cc_UC,0x0dd53c
0dd52e  LAB_0dd52e: cmp r14,r1
0dd530  jmpr cc_NE,0x0dd538
0dd532  mov 0xd1f6,r14
0dd536  jmpr cc_UC,0x0dd53c
0dd538  LAB_0dd538: mov 0xd1f6,0xff1c
0dd53c  LAB_0dd53c: mov r4,r12
0dd53e  mov r5,r13
0dd540  add r4,#0xbe
0dd544  addc r5,#0x0
0dd546  calls 0x0dff00
0dd54a  mov 0xe6a6,r10
0dd54e  mov 0xe6a8,r11
0dd552  mov r4,r12
0dd554  mov r5,r13
0dd556  add r4,#0xc2
0dd55a  addc r5,#0x0
0dd55c  calls 0x0dff00
0dd560  mov r14,r10
0dd562  mov r15,r11
0dd564  sub r14,#0x1
0dd566  subc r15,#0x0
0dd568  mov r1,r14
0dd56a  mov r2,r15
0dd56c  sub r1,0xe6a6
0dd570  subc r2,0xe6a8
0dd574  jmpr cc_EQ,0x0dd5b6
0dd576  mov r4,r12
0dd578  mov r5,r13
0dd57a  add r4,#0xc6
0dd57e  addc r5,#0x0
0dd580  calls 0x0dff00
0dd584  mov r1,r10
0dd586  mov r2,r11
0dd588  sub r1,#0x2
0dd58a  subc r2,#0x0
0dd58c  mov r3,r1
0dd58e  mov r4,r2
0dd590  sub r3,0xe6a6
0dd594  subc r4,0xe6a8
0dd598  jmpr cc_EQ,0x0dd5b6
0dd59a  mov r3,r14
0dd59c  mov r4,r15
0dd59e  sub r3,r1
0dd5a0  subc r4,r2
0dd5a2  jmpr cc_NE,0x0dd5ae
0dd5a4  mov 0xe6a6,r14
0dd5a8  mov 0xe6a8,r15
0dd5ac  jmpr cc_UC,0x0dd5b6
0dd5ae  LAB_0dd5ae: mov 0xe6a6,0xff1c
0dd5b2  mov 0xe6a8,0xff1c
0dd5b6  LAB_0dd5b6: add r12,#0xca
0dd5ba  addc r13,#0x0
0dd5bc  exts r13, #0x1
0dd5be  mov r12,[r12]
0dd5c0  mov 0xe6aa,r12
0dd5c4  rets
0dd5c6  LAB_0dd5c6: mov 0xd1f6,0xff1c
0dd5ca  mov 0xe6a6,0xff1c
0dd5ce  mov 0xe6a8,0xff1c
0dd5d2  mov 0xe6aa,0xff1c
0dd5d6  rets
*/
