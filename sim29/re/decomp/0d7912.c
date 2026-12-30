// tq_esp_gearbox_boot_init @ 0d7912  (102 bytes)

/* Boot init (0dd90c): initializes ESP gearbox loss/ratio state, trans oil temp 0xF70C = start ECT,
   nominal ratio 0xD33A = 0xFFFF, torque ceilings 0xD33C/0xD33E = 0x7FFF */

void tq_esp_gearbox_boot_init(void)

{
  undefined2 uVar1;
  byte bVar2;
  ushort uVar3;
  
  DAT_00e347 = 1;
  uVar1 = v_tq_flywheel;
  DAT_00d354 = uVar1;
  DAT_00d350 = 0;
  DAT_00d352 = uVar1;
  bVar2 = v_ect_at_start;
  v_gbox_oil_temp = (ushort)bVar2 << 8;
  DAT_00f40f = v_ect_at_start;
  uVar3 = v_tq_flags_a;
  v_tq_flags_a = uVar3 & 0xff7f;
  uVar3 = v_tq_flags_a;
  v_tq_flags_a = uVar3 & 0xfeff;
  uVar3 = v_tq_flags_a;
  v_tq_flags_a = uVar3 & 0xffbf;
  DAT_00d33c = 0x7fff;
  v_tq_esp_lim_eng = 0x7fff;
  v_gbox_ratio_nom = 0xffff;
  v_gbox_gear_esp = 0;
  uVar3 = v_tq_flags_a;
  v_tq_flags_a = uVar3 & 0xffdf;
  DAT_00d344 = c_gbox_ratio_g1_hi;
  DAT_00d346 = c_gbox_ratio_g1_hi;
  DAT_00d34c = 0;
  DAT_00d34e = 0;
  v_tq_gbox_loss = 0;
  return;
}


/* ---- disassembly ----
0d7912  movb RL4,#0x1
0d7914  movb 0xe347,RL4
0d7918  mov r4,0xc8d6
0d791c  mov 0xd354,r4
0d7920  mov 0xd350,0xff1c
0d7924  mov 0xd352,r4
0d7928  movbz r5,0xe310
0d792c  shl r5,#0x8
0d792e  mov 0xf70c,r5
0d7932  movb RL4,0xe310
0d7936  movb 0xf40f,RL4
0d793a  bclr 0xfd80.0x7
0d793c  bclr 0xfd80.0x8
0d793e  bclr 0xfd80.0x6
0d7940  mov r4,#0x7fff
0d7944  mov 0xd33c,r4
0d7948  mov r2,#0x7fff
0d794c  mov 0xd33e,r2
0d7950  mov 0xd33a,0xff1e
0d7954  movb 0xe341,0xff1c
0d7958  bclr 0xfd80.0x5
0d795a  mov r3,0x1db6
0d795e  mov 0xd344,r3
0d7962  mov r1,0x1db6
0d7966  mov 0xd346,r1
0d796a  mov 0xd34c,0xff1c
0d796e  mov 0xd34e,0xff1c
0d7972  mov 0xd340,0xff1c
0d7976  rets
*/
