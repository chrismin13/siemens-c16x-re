// fuel_inj_angle_calc @ 0d688e  (350 bytes)

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* Works out when the injectors open: 0xCD22, tooth of 6 crank degrees, 0 to 100, bigger = later (a
   start, not an end angle). Running: map 0x92626 by revs and whole pulse 0xE718 (petrol + opening
   delay) + cam position shift 0xE6F4 (map 0x9260E - 60) + cold shift 0xCBE8 (map 0x7722A - 30 times
   weight 0xCB59, 0) + (intake cam position 0xD41E - park 0x70104)/16 + shift 0x7721A with the
   intake flap switched (FD7A.2). Starter turning: map 0x9261A + cold shift. Camshaft sensor failed
   (FD3C.1): fixed 0x700C3. Then + (32768 - 0x700A6)/16. Called by 0d5f32 with each new petrol
   amount and by 0d5f28 */

void fuel_inj_angle_calc(void)

{
  undefined1 uVar1;
  char cVar2;
  undefined2 uVar3;
  ushort uVar4;
  ushort uVar5;
  
  v_inj_qty_total = lib_add_sat_u16(v_inj_quantity,DAT_00f6c0);
  uVar1 = lib_map2d_u8_x8y8(0xa60e,v_cam_in_pos_filt,v_cam_ex_pos_filt);
  DAT_00e6f4 = lib_sub_s16_u16_sat_s16(uVar1,0x3c);
  lib_axis_set_a_u8(0xefd,0x1c,v_rpm32);
  lib_axis_set_b_u16(0x15da,0x1c,v_inj_qty_total);
  cVar2 = lib_split2d_u8(0x322a,0x1d);
  DAT_00cbe9 = lib_mul_s8_u8_shr8(cVar2 + -0x1e,v_inj_ang_ect_weight);
  cVar2 = DAT_00cbe9;
  if ((v_drv_flags2 & 0x2000) == 0) {
    cVar2 = lib_split2d_u8(0x320a,0x1d);
    cVar2 = cVar2 + -0x1e;
  }
  DAT_00cbea = cVar2;
  uVar3 = lib_lerp_s16((short)DAT_00cbe9,(short)DAT_00cbea,v_misf_warmup_blend);
  DAT_00cbe8 = lib_s16_to_s8_sat(uVar3);
  if ((v_eng_flags & 2) == 0) {
    if ((v_cru_flags & 2) == 0) {
      uVar4 = lib_map2d_u8_x8y16(0xa626,v_rpm32,v_inj_qty_total);
      uVar4 = (uVar4 & 0xff) + DAT_00e6f4 + (short)DAT_00cbe8 +
              ((short)(((ushort)((short)((ushort)v_cam_in_pos_filt - (ushort)c_cam_in_park) >> 3) >>
                       0xc) + ((ushort)v_cam_in_pos_filt - (ushort)c_cam_in_park)) >> 4);
      if ((DAT_00fd7a & 4) != 0) {
        uVar5 = lib_split2d_u8(0x321a,0x1d);
        uVar4 = uVar4 + ((uVar5 & 0xff) - 0x1e);
      }
    }
    else {
      uVar4 = (ushort)c_inj_angle_fixed;
    }
  }
  else {
    uVar4 = lib_map2d_u8_x8y16(0xa61a,v_rpm32,v_inj_qty_total);
    cVar2 = lib_split2d_u8(0x322a,0x1d);
    cVar2 = lib_mul_s8_u8_shr8(cVar2 + -0x1e,v_inj_ang_ect_weight);
    uVar4 = (uVar4 & 0xff) + (short)cVar2;
  }
  uVar3 = lib_s16_max0(uVar4 + ((short)(((ushort)(-0x8000 - ram0x0700a6 >> 3) >> 0xc) +
                                       (-0x8000 - ram0x0700a6)) >> 4));
  v_inj_start_tooth = lib_clamp_u16(uVar3,0,100);
  return;
}


/* ---- disassembly ----
0d688e  mov [-r0],r8
0d6890  mov r12,0xf6b2
0d6894  mov r13,0xf6c0
0d6898  calls 0x0a42e6
0d689c  mov 0xe718,r4
0d68a0  mov r12,#0xa60e
0d68a4  movbz r13,0xd41e
0d68a8  movbz r14,0xd552
0d68ac  calls 0x0a36bc
0d68b0  movbz r12,RL4
0d68b2  mov r13,#0x3c
0d68b6  calls 0x0a4e3a
0d68ba  mov 0xe6f4,r4
0d68be  mov r12,#0xefd
0d68c2  mov r13,#0x1c
0d68c6  movbz r14,0xcada
0d68ca  calls 0x0a3002
0d68ce  mov r12,#0x15da
0d68d2  mov r13,#0x1c
0d68d6  mov r14,0xe718
0d68da  calls 0x0a310a
0d68de  mov r12,#0x322a
0d68e2  mov r13,#0x1d
0d68e6  calls 0x0a31d8
0d68ea  subb RL4,#0x1e
0d68ee  movbz r12,RL4
0d68f0  movbz r13,0xcb59
0d68f4  calls 0x0a4884
0d68f8  movb 0xcbe9,RL4
0d68fc  jnb 0xfd42.0xd,0x0d6906
0d6900  movb 0xcbea,RL4
0d6904  jmpr cc_UC,0x0d691a
0d6906  LAB_0d6906: mov r12,#0x320a
0d690a  mov r13,#0x1d
0d690e  calls 0x0a31d8
0d6912  subb RL4,#0x1e
0d6916  movb 0xcbea,RL4
0d691a  LAB_0d691a: movbs r12,0xcbe9
0d691e  movbs r13,0xcbea
0d6922  mov r14,0xd1d4
0d6926  calls 0x0a4352
0d692a  mov r12,r4
0d692c  calls 0x0a4d0e
0d6930  movb 0xcbe8,RL4
0d6934  jnb 0xfdbe.0x1,0x0d696a
0d6938  mov r12,#0xa61a
0d693c  movbz r13,0xcada
0d6940  mov r14,0xe718
0d6944  calls 0x0a37e4
0d6948  movbz r8,RL4
0d694a  mov r12,#0x322a
0d694e  mov r13,#0x1d
0d6952  calls 0x0a31d8
0d6956  subb RL4,#0x1e
0d695a  movbz r12,RL4
0d695c  movbz r13,0xcb59
0d6960  calls 0x0a4884
0d6964  movbs r12,RL4
0d6966  add r8,r12
0d6968  jmpr cc_UC,0x0d69be
0d696a  LAB_0d696a: jb 0xfd3c.0x1,0x0d69ba
0d696e  mov r12,#0xa626
0d6972  movbz r13,0xcada
0d6976  mov r14,0xe718
0d697a  calls 0x0a37e4
0d697e  movbz r8,RL4
0d6980  add r8,0xe6f4
0d6984  movbs r12,0xcbe8
0d6988  add r8,r12
0d698a  movbz r12,0xd41e
0d698e  movbz r13,0x104
0d6992  sub r12,r13
0d6994  mov r13,r12
0d6996  ashr r13,#0x3
0d6998  shr r13,#0xc
0d699a  add r13,r12
0d699c  ashr r13,#0x4
0d699e  add r8,r13
0d69a0  jnb 0xfd7a.0x2,0x0d69be
0d69a4  mov r12,#0x321a
0d69a8  mov r13,#0x1d
0d69ac  calls 0x0a31d8
0d69b0  movbz r12,RL4
0d69b2  sub r12,#0x1e
0d69b6  add r8,r12
0d69b8  jmpr cc_UC,0x0d69be
0d69ba  LAB_0d69ba: movbz r8,0xc3
0d69be  LAB_0d69be: mov r12,#0x8000
0d69c2  sub r12,0xa6
0d69c6  mov r13,r12
0d69c8  ashr r13,#0x3
0d69ca  shr r13,#0xc
0d69cc  add r13,r12
0d69ce  ashr r13,#0x4
0d69d0  add r8,r13
0d69d2  mov r12,r8
0d69d4  calls 0x0a4ca2
0d69d8  mov r12,r4
0d69da  mov r13,#0x0
0d69dc  mov r14,#0x64
0d69e0  calls 0x0a478a
0d69e4  movb 0xcd22,RL4
0d69e8  mov r8,[r0+]
0d69ea  rets
*/
