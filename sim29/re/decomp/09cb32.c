// tq_gear_sel_10ms @ 09cb32  (24 bytes)

/* 10 ms (task 0x12 0d2860): updates unified active gear index v_tq_gear_act (0xE013) from v_gear_mt
   (0xE062) or v_gear_at (0xE063) via 0xFDF4.3 */

void tq_gear_sel_10ms(void)

{
  undefined1 uVar1;
  ushort uVar2;
  
  uVar2 = v_sys_cfg_flags;
  if ((uVar2 & 8) == 0) {
    uVar1 = v_gear_mt;
    v_tq_gear_act = uVar1;
    return;
  }
  uVar1 = v_gear_at;
  v_tq_gear_act = uVar1;
  return;
}


/* ---- disassembly ----
09cb32  jnb 0xfdf4.0x3,0x09cb40
09cb36  movb RL4,0xe063
09cb3a  movb 0xe013,RL4
09cb3e  rets
09cb40  LAB_09cb40: movb RL4,0xe062
09cb44  movb 0xe013,RL4
09cb48  rets
*/
