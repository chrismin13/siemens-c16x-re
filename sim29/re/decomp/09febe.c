// eng_time_run_exit @ 09febe  (8 bytes)

/* Engine run-exit hook (0dddec): sets was-running flag 0xFDF4.4 if 0xFDAA.12 active */

void eng_time_run_exit(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fdaa;
  if ((uVar1 & 0x1000) != 0) {
    uVar1 = v_sys_cfg_flags;
    v_sys_cfg_flags = uVar1 | 0x10;
  }
  return;
}


/* ---- disassembly ----
09febe  jnb 0xfdaa.0xc,0x09fec4
09fec2  bset 0xfdf4.0x4
09fec4  LAB_09fec4: rets
*/
