// tq_gear_sel_boot_init @ 09cb1a  (24 bytes)

/* Boot init (0dd90c): selects active gear 0xE013 from v_gear_mt (0xE062) or v_gear_at (0xE063) via
   0xFDF4.3 */

void tq_gear_sel_boot_init(void)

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
09cb1a  jnb 0xfdf4.0x3,0x09cb28
09cb1e  movb RL4,0xe063
09cb22  movb 0xe013,RL4
09cb26  rets
09cb28  LAB_09cb28: movb RL4,0xe062
09cb2c  movb 0xe013,RL4
09cb30  rets
*/
