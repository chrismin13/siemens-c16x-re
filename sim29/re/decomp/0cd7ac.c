// drv_at_gear_fault_upd @ 0cd7ac  (40 bytes)

/* Called by drv_vss_gear_calc (0dbfc6): updates AT gear-invalid flag 0xFD5C.0 (always 1 on MT where
   !0xFDF4.3) */

void drv_at_gear_fault_upd(void)

{
  ushort uVar1;
  undefined2 uVar2;
  ushort uVar3;
  
  uVar1 = DAT_00fdaa;
  if ((uVar1 & 0x1000) != 0) {
    uVar1 = v_sys_cfg_flags;
    if (((((uVar1 & 0x800) == 0) && (uVar1 = v_sys_cfg_flags, (uVar1 & 0x100) == 0)) &&
        (uVar1 = v_misf_ubatt_flags, (uVar1 & 0x2000) == 0)) &&
       (uVar1 = v_sys_cfg_flags, (uVar1 & 8) != 0)) {
      uVar1 = PSW;
      PSW = uVar1 & 0xffbf;
    }
    else {
      uVar1 = PSW;
      PSW = uVar1 | 0x40;
    }
    uVar2 = v_mon_flags_fd5c;
    uVar3 = PSW;
    uVar1 = v_mon_flags_fd5c;
    v_mon_flags_fd5c = uVar1 & 0xfffe | (uVar3 & 0x40) >> 6;
  }
  return;
}


/* ---- disassembly ----
0cd7ac  jnb 0xfdaa.0xc,0x0cd7d2
0cd7b0  jb 0xfdf4.0xb,0x0cd7c8
0cd7b4  jmpr cc_UC,0x0cd7b6
0cd7b6  LAB_0cd7b6: jb 0xfdf4.0x8,0x0cd7c8
0cd7ba  jmpr cc_UC,0x0cd7bc
0cd7bc  LAB_0cd7bc: jb 0xfd10.0xd,0x0cd7c8
0cd7c0  jmpr cc_UC,0x0cd7c2
0cd7c2  LAB_0cd7c2: jb 0xfdf4.0x3,0x0cd7cc
0cd7c6  jmpr cc_UC,0x0cd7c8
0cd7c8  LAB_0cd7c8: bset 0xff10.0x6
0cd7ca  jmpr cc_UC,0x0cd7ce
0cd7cc  LAB_0cd7cc: bclr 0xff10.0x6
0cd7ce  LAB_0cd7ce: bmov 0xfd5c.0x0,0xff10.0x6
0cd7d2  LAB_0cd7d2: rets
*/
