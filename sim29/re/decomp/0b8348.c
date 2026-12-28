// FUN_0b8348 @ 0b8348  (100 bytes)

void FUN_0b8348(void)

{
  DAT_00cb58 = 0;
  DAT_00cb5a = 0;
  if (DAT_001862 == '\x01') {
    DAT_00cb7e = 1;
    DAT_00cc94 = 0;
    return;
  }
  if (DAT_001862 == '\x02') {
    DAT_00cb7e = 0;
    DAT_00cc94 = 1;
    return;
  }
  if (DAT_001862 == '\0') {
    DAT_00cb7e = 0;
    DAT_00cc94 = 0;
    return;
  }
  if (DAT_001862 != '\b') {
    DAT_00cb7e = 0;
    DAT_00cc94 = 0;
    return;
  }
  DAT_00cb7e = 1;
  DAT_00cc94 = 1;
  return;
}


/* ---- disassembly ----
0b8348  mov 0xcb58,0xff1c
0b834c  mov 0xcb5a,0xff1c
0b8350  movb RL4,0x1862
0b8354  cmpb RL4,#0x1
0b8356  jmpr cc_NE,0x0b8364
0b8358  movb RL5,#0x1
0b835a  movb 0xcb7e,RL5
0b835e  movb 0xcc94,0xff1c
0b8362  rets
0b8364  LAB_0b8364: movb RL4,0x1862
0b8368  cmpb RL4,#0x2
0b836a  jmpr cc_NE,0x0b8378
0b836c  movb 0xcb7e,0xff1c
0b8370  movb RL5,#0x1
0b8372  movb 0xcc94,RL5
0b8376  rets
0b8378  LAB_0b8378: movb RL4,0x1862
0b837c  cmpb RL4,#0x0
0b837e  jmpr cc_NE,0x0b838a
0b8380  movb 0xcb7e,0xff1c
0b8384  movb 0xcc94,0xff1c
0b8388  rets
0b838a  LAB_0b838a: movb RL4,0x1862
0b838e  cmpb RL4,#0x8
0b8392  jmpr cc_NE,0x0b83a2
0b8394  movb RL5,#0x1
0b8396  movb 0xcb7e,RL5
0b839a  movb RL3,#0x1
0b839c  movb 0xcc94,RL3
0b83a0  rets
0b83a2  LAB_0b83a2: movb 0xcb7e,0xff1c
0b83a6  movb 0xcc94,0xff1c
0b83aa  rets
*/
