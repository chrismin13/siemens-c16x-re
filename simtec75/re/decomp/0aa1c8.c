// ign_retard_lim_calc @ 0aa1c8  (102 bytes)

/* CORRECTS ign_ofs_rpm_load in 04_0a5.tsv: 0xC1B8 is the maximum permitted retard from optimum,
   map(rpm, load) - C1BA */

void ign_retard_lim_calc(void)

{
  byte bVar1;
  char cVar2;
  
  if ((v_tq_ctrl_flags & 2) != 0) {
    bVar1 = lib_map2d_u8_x8y8(0x8958,v_rpm32,v_air_charge_pred._1_1_);
    if ((short)((ushort)bVar1 - (short)v_ign_cool_ofs) < 0x100) {
      bVar1 = lib_map2d_u8_x8y8(0x8958,v_rpm32,v_air_charge_pred._1_1_);
      if ((short)(ushort)bVar1 < (short)v_ign_cool_ofs) {
        v_ign_retard_lim = '\0';
      }
      else {
        cVar2 = lib_map2d_u8_x8y8(0x8958,v_rpm32,v_air_charge_pred._1_1_);
        v_ign_retard_lim = cVar2 - v_ign_cool_ofs;
      }
    }
    else {
      v_ign_retard_lim = -1;
    }
  }
  return;
}


/* ---- disassembly ----
0aa1c8  jnb 0xfd6c.0x1,0x0aa22c
0aa1cc  mov r12,#0x8958
0aa1d0  movbz r13,0xcada
0aa1d4  movbz r14,0xd6df
0aa1d8  calls 0x0a36bc
0aa1dc  movbz r12,RL4
0aa1de  movbs r13,0xc1ba
0aa1e2  sub r12,r13
0aa1e4  cmp r12,#0xff
0aa1e8  jmpr cc_SLE,0x0aa1f0
0aa1ea  mov r12,#0xff
0aa1ee  jmpr cc_UC,0x0aa226
0aa1f0  LAB_0aa1f0: mov r12,#0x8958
0aa1f4  movbz r13,0xcada
0aa1f8  movbz r14,0xd6df
0aa1fc  calls 0x0a36bc
0aa200  movbz r12,RL4
0aa202  movbs r13,0xc1ba
0aa206  cmp r12,r13
0aa208  jmpr cc_SGE,0x0aa20e
0aa20a  mov r12,#0x0
0aa20c  caseD_f: jmpr cc_UC,0x0aa226
0aa20e  LAB_0aa20e: mov r12,#0x8958
0aa212  movbz r13,0xcada
0aa216  movbz r14,0xd6df
0aa21a  calls 0x0a36bc
0aa21e  movbz r12,RL4
0aa220  movbs r13,0xc1ba
0aa224  sub r12,r13
0aa226  LAB_0aa226: mov r1,r12
0aa228  movb 0xc1b8,RL1
0aa22c  LAB_0aa22c: rets
*/
