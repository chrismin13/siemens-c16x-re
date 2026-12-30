// air_adapt_boot_snapshot @ 0c83de  (26 bytes)

/* Boot init (0dd90c): snapshots NVM area trims 0xC33A/0xC33E/0xC33C into 0xD084/0xD086/0xD088 */

void air_adapt_boot_snapshot(void)

{
  undefined2 uVar1;
  
  uVar1 = v_air_area_add_nvm;
  DAT_00d084 = uVar1;
  uVar1 = v_air_area_mult_nvm;
  DAT_00d086 = uVar1;
  uVar1 = v_air_area_add_lt_nvm;
  DAT_00d088 = uVar1;
  return;
}


/* ---- disassembly ----
0c83de  mov r4,0xc33a
0c83e2  mov 0xd084,r4
0c83e6  mov r5,0xc33e
0c83ea  mov 0xd086,r5
0c83ee  mov r2,0xc33c
0c83f2  mov 0xd088,r2
0c83f6  rets
*/
