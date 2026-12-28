// mon_cnt_dec @ 0a4f50  (42 bytes)

/* complement-checked byte debounce counter [R12]/~[R13] -= 1 down to 0; mismatch sets
   0xFD94.7/clears 0xFDFE.11 */

void mon_cnt_dec(ushort param_1,ushort param_2)

{
  char cVar1;
  byte bVar2;
  
  cVar1 = *(char *)((uint3)(param_1 & 0x3fff) + 0x70000);
  if (*(byte *)((uint3)(param_1 & 0x3fff) + 0x70000) !=
      (byte)~*(byte *)((uint3)(param_2 & 0x3fff) + 0x70000)) {
    v_mon_status = v_mon_status | 0x80;
    DAT_00fdfe = DAT_00fdfe & 0xf7ff;
  }
  if (cVar1 != '\0') {
    bVar2 = cVar1 - 1;
    *(byte *)((uint3)(param_1 & 0x3fff) + 0x70000) = bVar2;
    *(byte *)((uint3)(param_2 & 0x3fff) + 0x70000) = ~bVar2;
    if (*(byte *)((uint3)(param_1 & 0x3fff) + 0x70000) != bVar2) {
      v_mon_status = v_mon_status | 0x80;
      DAT_00fdfe = DAT_00fdfe & 0xf7ff;
    }
  }
  return;
}


/* ---- disassembly ----
0a4f50  movb RL1,[r12]
0a4f52  movb RL2,[r12]
0a4f54  movb RL3,[r13]
0a4f56  cplb RL3
0a4f58  cmpb RL2,RL3
0a4f5a  jmpr cc_EQ,0x0a4f60
0a4f5c  bset 0xfd94.0x7
0a4f5e  bclr 0xfdfe.0xb
0a4f60  LAB_0a4f60: cmpb RL1,#0x0
0a4f62  jmpr cc_EQ,0x0a4f78
0a4f64  subb RL1,#0x1
0a4f66  movb [r12],RL1
0a4f68  movb RL2,RL1
0a4f6a  cplb RL2
0a4f6c  movb [r13],RL2
0a4f6e  movb RL2,[r12]
0a4f70  cmpb RL2,RL1
0a4f72  jmpr cc_EQ,0x0a4f78
0a4f74  bset 0xfd94.0x7
0a4f76  bclr 0xfdfe.0xb
0a4f78  LAB_0a4f78: rets
*/
