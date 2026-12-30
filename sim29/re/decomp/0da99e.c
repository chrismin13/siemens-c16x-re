// tq_tcu_ext_init @ 0da99e  (32 bytes)

/* boot init (0dd90c): clears AT/TCU torque limits 0xD460/0xD464=0x7FFF, min reqs 0xD45E/0xD462=0,
   0xD466=0, 0xFD84.13=0 */

void tq_tcu_ext_init(void)

{
  ushort uVar1;
  
  uVar1 = v_mon_tq_flags;
  v_mon_tq_flags = uVar1 & 0xdfff;
  v_tq_tcu_min_ign = 0;
  v_tq_tcu_max_ign = 0x7fff;
  v_tq_tcu_min_air = 0;
  v_tq_tcu_max_air = 0x7fff;
  v_tq_can_net_curr = 0;
  return;
}


/* ---- disassembly ----
0da99e  bclr 0xfd84.0xd
0da9a0  mov 0xd45e,0xff1c
0da9a4  mov r4,#0x7fff
0da9a8  mov 0xd460,r4
0da9ac  mov 0xd462,0xff1c
0da9b0  mov r5,#0x7fff
0da9b4  mov 0xd464,r5
0da9b8  mov 0xd466,0xff1c
0da9bc  rets
*/
