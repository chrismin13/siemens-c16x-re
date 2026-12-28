// FUN_0b8632 @ 0b8632  (90 bytes)

void FUN_0b8632(void)

{
  char cVar1;
  
  cVar1 = DAT_00cb7e;
  if (cVar1 == '\0') {
    DAT_00f7ee = 0;
    DAT_00cc77 = 0;
    DAT_00cc78 = DAT_001864;
    DAT_00cc74 = DAT_001864;
    DAT_00cc71 = DAT_001864;
    DAT_00cc72 = DAT_001864;
    DAT_00cc73 = DAT_001864;
    DAT_00cc70 = DAT_001864;
  }
  cVar1 = DAT_00cc94;
  if (cVar1 == '\0') {
    DAT_00f7f0 = 0;
    DAT_00cd8d = 0;
    DAT_00cd8e = DAT_001863;
    DAT_00cd8a = DAT_001863;
    DAT_00cd87 = DAT_001863;
    DAT_00cd88 = DAT_001863;
    DAT_00cd89 = DAT_001863;
    DAT_00cd86 = DAT_001863;
  }
  return;
}


/* ---- disassembly ----
0b8632  movb RL4,0xcb7e
0b8636  cmpb RL4,#0x0
0b8638  jmpr cc_NE,0x0b865e
0b863a  mov 0xf7ee,0xff1c
0b863e  movb 0xcc77,0xff1c
0b8642  movb RL5,0x1864
0b8646  movb 0xcc78,RL5
0b864a  movb 0xcc74,RL5
0b864e  movb 0xcc71,RL5
0b8652  movb 0xcc72,RL5
0b8656  movb 0xcc73,RL5
0b865a  movb 0xcc70,RL5
0b865e  LAB_0b865e: movb RL4,0xcc94
0b8662  cmpb RL4,#0x0
0b8664  jmpr cc_NE,0x0b868a
0b8666  mov 0xf7f0,0xff1c
0b866a  movb 0xcd8d,0xff1c
0b866e  movb RL5,0x1863
0b8672  movb 0xcd8e,RL5
0b8676  movb 0xcd8a,RL5
0b867a  movb 0xcd87,RL5
0b867e  movb 0xcd88,RL5
0b8682  movb 0xcd89,RL5
0b8686  movb 0xcd86,RL5
0b868a  LAB_0b868a: rets
*/
