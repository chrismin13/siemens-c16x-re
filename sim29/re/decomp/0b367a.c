// ign_dwell_init @ 0b367a  (182 bytes)

/* Cold init (0dd90c): init dwell 0xF6C8 = 0xE460 = 0xF1F8E (1250), coil temp 0xE169 = map(0x92D64,
   ECT, IAT), timer counts 0xF888/8A/8C = dwell*1.5 */

ushort ign_dwell_init(void)

{
  undefined1 uVar1;
  ushort uVar2;
  undefined1 uVar3;
  ushort uVar4;
  
  v_ign_dwell_final = c_ign_dwell_init;
  v_ign_dwell_base = c_ign_dwell_init;
  DAT_00e167 = 0x80;
  uVar3 = v_ect;
  uVar1 = v_iat;
  uVar3 = lib_map2d_u8_x8y8(0x6d64,uVar3,uVar1);
  v_ign_coil_temp = uVar3;
  uVar4 = 0x80;
  v_ign_dwell_temp_fac = 0x80;
  uVar2 = v_ign_dwell_final;
  if (uVar2 < 0xaaaa) {
    uVar4 = uVar2 / 0xaaab;
    v_ign_dwell_ticks =
         (ushort)((uint)uVar2 * 0xc000) >> 0xf | (short)((uint)uVar2 * 0xc000 >> 0x10) << 1;
  }
  else {
    v_ign_dwell_ticks = 0xffff;
  }
  if (0xaaa9 < c_ign_dwell_init) {
    DAT_00f88a = 0xffff;
    DAT_00f88c = 0xffff;
    return uVar4;
  }
  DAT_00f88a = (ushort)((uint)c_ign_dwell_init * 0xc000) >> 0xf |
               (short)((uint)c_ign_dwell_init * 0xc000 >> 0x10) << 1;
  DAT_00f88c = (ushort)((uint)c_ign_dwell_init * 0xc000) >> 0xf |
               (short)((uint)c_ign_dwell_init * 0xc000 >> 0x10) << 1;
  return c_ign_dwell_init / 0xaaab;
}


/* ---- disassembly ----
0b367a  mov r4,0x1f8e
0b367e  mov 0xf6c8,r4
0b3682  mov 0xe460,r4
0b3686  movb RL4,#0x80
0b368a  movb 0xe167,RL4
0b368e  mov r12,#0x6d64
0b3692  movbz r13,0xe30e
0b3696  movbz r14,0xe311
0b369a  calls 0x0978a6
0b369e  movb 0xe169,RL4
0b36a2  movb RL5,#0x80
0b36a6  movb 0xe168,RL5
0b36aa  mov r4,0xf6c8
0b36ae  cmp r4,#0xaaa9
0b36b2  jmpr cc_UGT,0x0b36d2
0b36b4  mov r2,#0xc000
0b36b8  mulu r4,r2
0b36ba  mov r5,0xfe0c
0b36be  mov r4,0xfe0e
0b36c2  mov r2,r5
0b36c4  shr r4,#0xf
0b36c6  shr r5,#0xf
0b36c8  shl r2,#0x1
0b36ca  or r4,r2
0b36cc  mov 0xf888,r4
0b36d0  jmpr cc_UC,0x0b36d6
0b36d2  LAB_0b36d2: mov 0xf888,0xff1e
0b36d6  LAB_0b36d6: mov r4,0x1f8e
0b36da  cmp r4,#0xaaa9
0b36de  jmpr cc_UGT,0x0b36fe
0b36e0  mov r2,#0xc000
0b36e4  mulu r4,r2
0b36e6  mov r5,0xfe0c
0b36ea  mov r4,0xfe0e
0b36ee  mov r2,r5
0b36f0  shr r4,#0xf
0b36f2  shr r5,#0xf
0b36f4  shl r2,#0x1
0b36f6  or r4,r2
0b36f8  mov 0xf88a,r4
0b36fc  jmpr cc_UC,0x0b3702
0b36fe  LAB_0b36fe: mov 0xf88a,0xff1e
0b3702  LAB_0b3702: mov r4,0x1f8e
0b3706  cmp r4,#0xaaa9
0b370a  jmpr cc_UGT,0x0b372a
0b370c  mov r2,#0xc000
0b3710  mulu r4,r2
0b3712  mov r5,0xfe0c
0b3716  mov r4,0xfe0e
0b371a  mov r2,r5
0b371c  shr r4,#0xf
0b371e  shr r5,#0xf
0b3720  shl r2,#0x1
0b3722  or r4,r2
0b3724  mov 0xf88c,r4
0b3728  rets
0b372a  LAB_0b372a: mov 0xf88c,0xff1e
0b372e  rets
*/
