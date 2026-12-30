// fuel_afterstart_init @ 0d3b84  (54 bytes)

/* Crank-to-run hook (0dde06): initializes after-start enrichment base 0xE316 from IAT x ECT 2D map
   (938ea MT / 938f6 AT) and sets 0xFD74.11 */

void fuel_afterstart_init(void)

{
  undefined1 uVar1;
  ushort uVar2;
  undefined1 uVar3;
  
  uVar2 = v_sys_cfg_flags;
  if ((uVar2 & 8) == 0) {
    uVar3 = v_air_port_temp_cyl;
    uVar1 = v_ect;
    uVar3 = lib_map2d_u8_x8y8(0x78ea,uVar3,uVar1);
    DAT_00e316 = uVar3;
  }
  else {
    uVar3 = v_air_port_temp_cyl;
    uVar1 = v_ect;
    uVar3 = lib_map2d_u8_x8y8(0x78f6,uVar3,uVar1);
    DAT_00e316 = uVar3;
  }
  uVar2 = DAT_00fd74;
  if ((uVar2 & 0x1000) == 0) {
    uVar2 = DAT_00fd74;
    DAT_00fd74 = uVar2 | 0x800;
  }
  return;
}


/* ---- disassembly ----
0d3b84  jnb 0xfdf4.0x3,0x0d3b9e
0d3b88  mov r12,#0x78f6
0d3b8c  movbz r13,0xe26a
0d3b90  movbz r14,0xe30e
0d3b94  calls 0x0978a6
0d3b98  movb 0xe316,RL4
0d3b9c  jmpr cc_UC,0x0d3bb2
0d3b9e  LAB_0d3b9e: mov r12,#0x78ea
0d3ba2  movbz r13,0xe26a
0d3ba6  movbz r14,0xe30e
0d3baa  calls 0x0978a6
0d3bae  movb 0xe316,RL4
0d3bb2  LAB_0d3bb2: jb 0xfd74.0xc,0x0d3bb8
0d3bb6  bset 0xfd74.0xb
0d3bb8  LAB_0d3bb8: rets
*/
