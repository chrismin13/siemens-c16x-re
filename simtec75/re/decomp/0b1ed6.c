// imm_load_secret_block @ 0b1ed6  (170 bytes)

/* immobiliser: adopt a new pairing block from the buffer at R12 (0xC27F on a CAN learn, or the $3B
   DID 0x63 request). Writes code 0xCCF1/0xCCF0/0xCCEF/0xCCEE, env id 0xCCEC (big-endian), then the
   three secret arrays 0xCC81[12], 0xCC8D[12], 0xCCAD[16] byte-reversed (0x0b1f04..0x0b1f44), clears
   0xCCF2 bits0/1 (code now stored) and 0xCC9E.1, sets 0xD150.6, and if a free-start count exists
   releases via imm_state_clear (0b1452). Callers can_rx_488 (0b149e), diag_3b_did63 (0b831a) */

void imm_load_secret_block(ushort param_1)

{
  ushort uVar1;
  
  DAT_00ccf0._1_1_ = *(undefined1 *)((uint3)(param_1 & 0x3fff) + 0x70000);
  DAT_00ccf0._0_1_ = *(undefined1 *)((uint3)(param_1 + 1 & 0x3fff) + 0x70000);
  DAT_00ccee._1_1_ = *(undefined1 *)((uint3)(param_1 + 2 & 0x3fff) + 0x70000);
  DAT_00ccee._0_1_ = *(undefined1 *)((uint3)(param_1 + 3 & 0x3fff) + 0x70000);
  DAT_00ccec = CONCAT11(*(undefined1 *)((uint3)(param_1 + 4 & 0x3fff) + 0x70000),
                        *(undefined1 *)((uint3)(param_1 + 5 & 0x3fff) + 0x70000));
  param_1 = param_1 + 6;
  uVar1 = 0;
  do {
    (&DAT_00cc81)[0xb - uVar1] = *(undefined1 *)((uint3)(param_1 & 0x3fff) + 0x70000);
    param_1 = param_1 + 1;
    uVar1 = uVar1 + 1;
  } while (uVar1 < 0xc);
  uVar1 = 0;
  do {
    (&DAT_00cc8d)[0xb - uVar1] = *(undefined1 *)((uint3)(param_1 & 0x3fff) + 0x70000);
    param_1 = param_1 + 1;
    uVar1 = uVar1 + 1;
  } while (uVar1 < 0xc);
  uVar1 = 0;
  do {
    (&DAT_00ccad)[0xf - uVar1] = *(undefined1 *)((uint3)(param_1 & 0x3fff) + 0x70000);
    param_1 = param_1 + 1;
    uVar1 = uVar1 + 1;
  } while (uVar1 < 0x10);
  DAT_00ccf2 = DAT_00ccf2 & 0xfffc;
  DAT_00cc9e = DAT_00cc9e & 0xfd;
  v_diag_resp_req = v_diag_resp_req | 0x40;
  diag_send_resp_3b_ae(v_diag_resp_req);
  if (DAT_00cc80 != -1) {
    DAT_00fd34 = DAT_00fd34 & 0xefff;
    imm_state_clear();
    DAT_00cc9e = DAT_00cc9e | 0x40;
  }
  return;
}


/* ---- disassembly ----
0b1ed6  movb 0xccf1,[r12]
0b1eda  add r12,#0x1
0b1edc  movb 0xccf0,[r12]
0b1ee0  add r12,#0x1
0b1ee2  movb 0xccef,[r12]
0b1ee6  add r12,#0x1
0b1ee8  movb 0xccee,[r12]
0b1eec  add r12,#0x1
0b1eee  movb RL1,[r12]
0b1ef0  movbz r13,RL1
0b1ef2  shl r13,#0x8
0b1ef4  mov 0xccec,r13
0b1ef8  add r12,#0x1
0b1efa  movb RL1,[r12]
0b1efc  movbz r14,RL1
0b1efe  or 0xccec,r14
0b1f02  add r12,#0x1
0b1f04  mov r13,#0x0
0b1f06  LAB_0b1f06: movb RL1,[r12]
0b1f08  mov r14,#0xb
0b1f0a  sub r14,r13
0b1f0c  movb [r14+#0xcc81],RL1
0b1f10  add r12,#0x1
0b1f12  add r13,#0x1
0b1f14  cmp r13,#0xc
0b1f18  jmpr cc_C,0x0b1f06
0b1f1a  mov r13,#0x0
0b1f1c  LAB_0b1f1c: movb RL1,[r12]
0b1f1e  mov r14,#0xb
0b1f20  sub r14,r13
0b1f22  movb [r14+#0xcc8d],RL1
0b1f26  add r12,#0x1
0b1f28  add r13,#0x1
0b1f2a  cmp r13,#0xc
0b1f2e  jmpr cc_C,0x0b1f1c
0b1f30  mov r13,#0x0
0b1f32  LAB_0b1f32: movb RL1,[r12]
0b1f34  mov r14,#0xf
0b1f36  sub r14,r13
0b1f38  movb [r14+#0xccad],RL1
0b1f3c  add r12,#0x1
0b1f3e  add r13,#0x1
0b1f40  cmp r13,#0x10
0b1f44  jmpr cc_C,0x0b1f32
0b1f46  mov r12,#0xfffc
0b1f4a  and 0xccf2,r12
0b1f4e  movb RL1,#0xfd
0b1f52  andb 0xcc9e,RL1
0b1f56  mov r12,#0x40
0b1f5a  or 0xd150,r12
0b1f5e  mov r12,0xd150
0b1f62  calls 0x0b20e6
0b1f66  movb RL1,0xcc80
0b1f6a  cmpb RL1,#0xff
0b1f6e  jmpr cc_EQ,0x0b1f7e
0b1f70  bclr 0xfd34.0xc
0b1f72  calls 0x0b1452
0b1f76  movb RL1,#0x40
0b1f7a  orb 0xcc9e,RL1
0b1f7e  LAB_0b1f7e: rets
*/
