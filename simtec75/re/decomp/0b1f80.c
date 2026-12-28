// imm_diag_write_check @ 0b1f80  (294 bytes)

/* Car Pass check: request bytes [0..1] vs word 0xCCF0, [2..3] vs 0xCCEE (wire order = Car Pass
   reading order). Passes without compare if boot 0x003D00 == 0xFF or no code stored (0xFFFFFFFF).
   Locked out (0xCC9D.2) -> NRC 0xA4. Mismatch: attempts 0xCCA0 - 1, lockout 0xF676 from table
   0x90C0C, then nvm_adapt_block_rewrite (immediate flash write). Callers: $AE 60/6E/6F/7F, 0x488
   $3B 61/63/6C */

undefined1 imm_diag_write_check(ushort param_1)

{
  short sVar1;
  undefined2 local_4;
  undefined2 local_2;
  
  if (DAT_003d00 != -1) {
    if ((v_can_flags & 0x10) != 0) {
LAB_0b206e:
      nvm_adapt_block_rewrite();
      return DAT_00c794;
    }
    if ((DAT_00cc9d & 4) != 0) {
      if ((v_diag_ign_flags & 0x20) == 0) {
        v_diag_resp_req = v_diag_resp_req | 8;
        diag_send_resp_3b_ae(v_diag_resp_req);
      }
      else {
        v_diag_nrc = 0xa4;
        v_diag_ign_flags = v_diag_ign_flags & 0xffdf;
      }
      DAT_00c794 = 0;
      return 0;
    }
    local_2 = CONCAT11(*(undefined1 *)((uint3)(param_1 & 0x3fff) + 0x70000),
                       *(undefined1 *)((uint3)(param_1 + 1 & 0x3fff) + 0x70000));
    local_4 = CONCAT11(*(undefined1 *)((uint3)(param_1 + 2 & 0x3fff) + 0x70000),
                       *(undefined1 *)((uint3)(param_1 + 3 & 0x3fff) + 0x70000));
    if (DAT_00ccf0 + 1U != (ushort)(DAT_00ccee != 0xffff) || DAT_00ccee != 0xffff) {
      sVar1 = (local_2 - DAT_00ccf0) - (ushort)(local_4 < DAT_00ccee);
      if (sVar1 != 0 || local_4 - DAT_00ccee != 0) {
        imm_block_engine(local_4 - DAT_00ccee,sVar1);
        DAT_00e7ea = 0;
        DAT_00e7e8 = 0;
        if ((v_imm_attempts & 0xf) != 0) {
          v_imm_attempts = v_imm_attempts - 1;
        }
        DAT_00f676 = *(undefined2 *)((uint3)(((v_imm_attempts | 0x80) & 0xf) << 1) + 0x90c0c);
        DAT_00fd34 = DAT_00fd34 & 0xefff | 0x8000;
        v_can_flags = v_can_flags | 1;
        DAT_00ccf2 = DAT_00ccf2 | 4;
        DAT_00cc9d = DAT_00cc9d & 0xd | v_imm_attempts << 4 | 4;
        DAT_00cc9e = DAT_00cc9e & 0xf7;
        DAT_00c794 = 0;
        v_imm_attempts = v_imm_attempts | 0x80;
        goto LAB_0b206e;
      }
    }
    v_imm_attempts = 10;
    DAT_00ccf2 = DAT_00ccf2 & 0xfffb;
    DAT_00cc9d = DAT_00cc9d & 0xf | 0xa2;
    v_can_flags = v_can_flags & 0xfffe;
  }
  DAT_00c794 = 1;
  return 1;
}


/* ---- disassembly ----
0b1f80  sub r0,#0x4
0b1f82  extp 0x0, #0x1
0b1f86  movb RL1,0x3d00
0b1f8a  cmpb RL1,#0xff
0b1f8e  jmpa cc_EQ,0x0b2098
0b1f92  jb 0xfd36.0x4,0x0b206e
0b1f96  movb RL2,0xcc9d
0b1f9a  jb r2.0x2,0x0b1fda
0b1f9e  movb RL3,[r12+]
0b1fa0  movb [r0+#0x3],RL3
0b1fa4  movb RL4,[r12+]
0b1fa6  movb [r0+#0x2],RL4
0b1faa  movb RL5,[r12+]
0b1fac  movb [r0+#0x1],RL5
0b1fb0  movb [r0],[r12]
0b1fb2  mov r12,0xccee
0b1fb6  mov r13,0xccf0
0b1fba  sub r12,#0xffff
0b1fbe  subc r13,#0xffff
0b1fc2  jmpa cc_EQ,0x0b2074
0b1fc6  mov r12,[r0]
0b1fc8  mov r13,[r0+#0x2]
0b1fcc  sub r12,0xccee
0b1fd0  subc r13,0xccf0
0b1fd4  jmpa cc_EQ,0x0b2074
0b1fd8  jmpr cc_UC,0x0b2000
0b1fda  LAB_0b1fda: jnb 0xfd4a.0x5,0x0b1fea
0b1fde  movb RL1,#0xa4
0b1fe2  movb 0xf435,RL1
0b1fe6  bclr 0xfd4a.0x5
0b1fe8  jmpr cc_UC,0x0b1ff8
0b1fea  LAB_0b1fea: mov r12,#0x8
0b1fec  or 0xd150,r12
0b1ff0  mov r12,0xd150
0b1ff4  calls 0x0b20e6
0b1ff8  LAB_0b1ff8: movb 0xc794,0xff1c
0b1ffc  jmpa cc_UC,0x0b209e
0b2000  LAB_0b2000: calls 0x0b1430
0b2004  bclr 0xfd34.0xc
0b2006  mov 0xe7ea,0xff1c
0b200a  mov r12,0xe7ea
0b200e  mov 0xe7e8,r12
0b2012  movb RL1,0xcca0
0b2016  and r1,#0xf
0b201a  jmpr cc_EQ,0x0b2020
0b201c  addb 0xcca0,0xff1e
0b2020  LAB_0b2020: movb RL1,#0x80
0b2024  orb 0xcca0,RL1
0b2028  movb RL2,0xcca0
0b202c  and r2,#0xf
0b2030  shl r2,#0x1
0b2032  mov r12,[r2+#0x8c0c]
0b2036  mov 0xf676,r12
0b203a  bset 0xfd34.0xf
0b203c  bset 0xfd36.0x0
0b203e  mov r13,#0x4
0b2040  or 0xccf2,r13
0b2044  movb RL2,#0xf
0b2046  andb 0xcc9d,RL2
0b204a  movbz r3,0xcca0
0b204e  shl r3,#0x4
0b2050  orb 0xcc9d,RL3
0b2054  movb RL3,#0xfd
0b2058  andb 0xcc9d,RL3
0b205c  movb RL4,#0x4
0b205e  orb 0xcc9d,RL4
0b2062  movb RL5,#0xf7
0b2066  andb 0xcc9e,RL5
0b206a  movb 0xc794,0xff1c
0b206e  LAB_0b206e: calls 0x0b2190
0b2072  jmpr cc_UC,0x0b209e
0b2074  LAB_0b2074: movb RL1,#0xa
0b2076  movb 0xcca0,RL1
0b207a  mov r12,#0xfffb
0b207e  and 0xccf2,r12
0b2082  movb RL2,#0xf
0b2084  andb 0xcc9d,RL2
0b2088  movb RL3,#0xa0
0b208c  orb 0xcc9d,RL3
0b2090  movb RL4,#0x2
0b2092  orb 0xcc9d,RL4
0b2096  bclr 0xfd36.0x0
0b2098  LAB_0b2098: movb RL1,#0x1
0b209a  movb 0xc794,RL1
0b209e  LAB_0b209e: movb RL4,0xc794
0b20a2  add r0,#0x4
0b20a4  rets
*/
