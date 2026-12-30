// io_fpump_fb_mon_100ms @ 0ac98a  (108 bytes)

/* 100 ms ctrl task (0x27): monitors fuel-pump relay feedback pin 0xC948.11 vs commanded 0xFD2E.9
   with debounce timers 0xE114/15 -> 0xFD2E.10 */

void io_fpump_fb_mon_100ms(void)

{
  ushort uVar1;
  char cVar2;
  
  uVar1 = v_sys_cfg_flags;
  if (((uVar1 & 0x400) != 0) || (uVar1 = v_can_cat_flags_fd24, (uVar1 & 8) == 0)) {
    DAT_00e114 = c_fpump_fb_on_deb;
    DAT_00e115 = c_fpump_fb_off_deb;
    return;
  }
  uVar1 = v_thst_fpump_flags;
  if (((uVar1 & 0x200) == 0) || (uVar1 = v_can_rx_flags_b, (uVar1 & 0x800) != 0)) {
    DAT_00e114 = c_fpump_fb_on_deb;
  }
  else {
    cVar2 = DAT_00e114;
    if (cVar2 == '\0') {
      uVar1 = v_thst_fpump_flags;
      v_thst_fpump_flags = uVar1 | 0x400;
    }
    else {
      DAT_00e114 = cVar2 + -1;
    }
  }
  uVar1 = v_thst_fpump_flags;
  if (((uVar1 & 0x200) != 0) && (uVar1 = v_can_rx_flags_b, (uVar1 & 0x800) != 0)) {
    cVar2 = DAT_00e115;
    if (cVar2 != '\0') {
      DAT_00e115 = cVar2 + -1;
      return;
    }
    uVar1 = v_thst_fpump_flags;
    v_thst_fpump_flags = uVar1 & 0xfbff;
    return;
  }
  DAT_00e115 = c_fpump_fb_off_deb;
  return;
}


/* ---- disassembly ----
0ac98a  jb 0xfdf4.0xa,0x0ac9e4
0ac98e  jnb 0xfd24.0x3,0x0ac9e4
0ac992  jnb 0xfd2e.0x9,0x0ac9b2
0ac996  mov r4,0xc948
0ac99a  jb r4.0xb,0x0ac9b2
0ac99e  movb RL4,0xe114
0ac9a2  cmpb RL4,#0x0
0ac9a4  jmpr cc_ULE,0x0ac9ae
0ac9a6  subb RL4,#0x1
0ac9a8  movb 0xe114,RL4
0ac9ac  jmpr cc_UC,0x0ac9ba
0ac9ae  LAB_0ac9ae: bset 0xfd2e.0xa
0ac9b0  jmpr cc_UC,0x0ac9ba
0ac9b2  LAB_0ac9b2: movb RL4,0x1960
0ac9b6  movb 0xe114,RL4
0ac9ba  LAB_0ac9ba: jnb 0xfd2e.0x9,0x0ac9da
0ac9be  mov r4,0xc948
0ac9c2  jnb r4.0xb,0x0ac9da
0ac9c6  movb RL4,0xe115
0ac9ca  cmpb RL4,#0x0
0ac9cc  jmpr cc_ULE,0x0ac9d6
0ac9ce  subb RL4,#0x1
0ac9d0  movb 0xe115,RL4
0ac9d4  rets
0ac9d6  LAB_0ac9d6: bclr 0xfd2e.0xa
0ac9d8  rets
0ac9da  LAB_0ac9da: movb RL4,0x1956
0ac9de  movb 0xe115,RL4
0ac9e2  rets
0ac9e4  LAB_0ac9e4: movb RL4,0x1960
0ac9e8  movb 0xe114,RL4
0ac9ec  movb RL5,0x1956
0ac9f0  movb 0xe115,RL5
0ac9f4  rets
*/
