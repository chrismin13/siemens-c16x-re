// obd_warmup_cyc_eval_1s @ 0afc66  (58 bytes)

/* 1 s OBD task (0b039e): checks EOBD warm-up cycle (ECT 0xE30E > 0xF1F74=70.5 C & rise >
   0xF1F73=+22.5 C from start ECT 0xE310) -> sets 0xFD36.1/2 & calls obd_warmup_cnt_inc */

void obd_warmup_cyc_eval_1s(void)

{
  byte bVar1;
  byte bVar2;
  ushort uVar3;
  
  uVar3 = v_obd_dc_mil_flags;
  if ((((uVar3 & 1) != 0) && (uVar3 = v_ign_flags_a, (uVar3 & 8) == 0)) &&
     (bVar1 = v_ect, c_obd_warmup_ect_th < bVar1)) {
    uVar3 = v_obd_dc_mil_flags;
    v_obd_dc_mil_flags = uVar3 | 2;
    bVar2 = v_ect_at_start;
    bVar1 = v_ect;
    if ((short)((ushort)bVar2 + (ushort)c_obd_warmup_dect_th + -0x40) < (short)(ushort)bVar1) {
      uVar3 = v_obd_dc_mil_flags;
      if ((uVar3 & 4) == 0) {
        obd_warmup_cnt_inc();
      }
      uVar3 = v_obd_dc_mil_flags;
      v_obd_dc_mil_flags = uVar3 | 4;
    }
  }
  return;
}


/* ---- disassembly ----
0afc66  mov [-r0],r9
0afc68  jnb 0xfd36.0x0,0x0afc9c
0afc6c  jb 0xfd38.0x3,0x0afc9c
0afc70  movb RL4,0xe30e
0afc74  cmpb RL4,0x1f74
0afc78  jmpr cc_ULE,0x0afc9c
0afc7a  bset 0xfd36.0x1
0afc7c  movbz r9,0xe310
0afc80  movbz r4,0x1f73
0afc84  add r9,r4
0afc86  sub r9,#0x40
0afc8a  movbz r4,0xe30e
0afc8e  cmp r4,r9
0afc90  jmpr cc_SLE,0x0afc9c
0afc92  jb 0xfd36.0x2,0x0afc9a
0afc96  calls 0x0b21f4
0afc9a  LAB_0afc9a: bset 0xfd36.0x2
0afc9c  LAB_0afc9c: mov r9,[r0+]
0afc9e  rets
*/
