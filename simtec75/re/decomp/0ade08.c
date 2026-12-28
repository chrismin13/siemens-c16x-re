// diag_svc_3e @ 0ade08  (54 bytes)

/* $3E tester present (no reply on 0x101), refresh S3 timer */

void diag_svc_3e(void)

{
  if (DAT_00f400 == DAT_00f3fe < 0x101 && DAT_00f3fe == 0x101) {
    DAT_00fd02 = DAT_00fd02 | 0x40;
  }
  if (v_diag_len == 1) {
    v_diag_nrc = 0;
    if ((DAT_00fd02 & 0x400) != 0) {
      DAT_00f604 = DAT_00f42e;
      return;
    }
  }
  else {
    v_diag_nrc = 0x12;
  }
  return;
}


/* ---- disassembly ----
0ade08  mov r12,0xf3fe
0ade0c  mov r13,0xf400
0ade10  sub r12,#0x101
0ade14  subc r13,#0x0
0ade16  jmpr cc_NE,0x0ade1a
0ade18  bset 0xfd02.0x6
0ade1a  LAB_0ade1a: mov r12,0xf428
0ade1e  cmp r12,#0x1
0ade20  jmpr cc_NE,0x0ade34
0ade22  movb 0xf435,0xff1c
0ade26  jnb 0xfd02.0xa,0x0ade3c
0ade2a  mov r13,0xf42e
0ade2e  mov 0xf604,r13
0ade32  rets
0ade34  LAB_0ade34: movb RL1,#0x12
0ade38  movb 0xf435,RL1
0ade3c  LAB_0ade3c: rets
*/
