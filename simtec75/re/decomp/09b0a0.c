// knk_window_on @ 09b0a0  (56 bytes)

/* Starts the knock listening windows: interrupt CC12 toggles pin P2.12 (the knock chip input that
   starts and stops the listening) on crank teeth. First windows, by firing-order index i (cylinders
   1, 3, 4, 2): start tooth 19 + 30 i into 0xCDE3, end tooth 26 + 30 i into 0xCDE7, 7 teeth = 42°,
   beginning 18° after firing top dead centre; knk_ctrl_task 0c1de4 replaces them with map values.
   Called by the power state hooks 0dfb2a, 0dfb38, 0dfbae, 0dfbd8 and 0dfc92 */

void knk_window_on(void)

{
  char cVar1;
  ushort uVar2;
  
  CC12 = 0xfff;
  __atomic(1);
  CC12IC = CC12IC & 0xffa6 | 0xff;
  __atomic(1);
  CCM3 = CCM3 & 0xfffa | 0xf;
  uVar2 = 0;
  do {
    cVar1 = (char)uVar2 * '\x1e';
    (&v_knk_win_start)[uVar2] = cVar1 + '\x13';
    (&v_knk_win_end)[uVar2] = cVar1 + '\x1a';
    uVar2 = uVar2 + 1;
  } while (uVar2 < 4);
  return;
}


/* ---- disassembly ----
09b0a0  mov 0xfe98,#0xfff
09b0a4  atomic #0x1
09b0a6  bfldl 0xff90,#0x59,#0xff
09b0aa  atomic #0x1
09b0ac  bfldl 0xff58,#0x5,#0xf
09b0b0  mov r12,#0x0
09b0b2  LAB_09b0b2: mov r13,r12
09b0b4  shl r13,#0x4
09b0b6  sub r13,r12
09b0b8  shl r13,#0x1
09b0ba  mov r14,#0x13
09b0be  add r14,r13
09b0c0  mov r1,r14
09b0c2  movb [r12+#0xcde3],RL1
09b0c6  add r13,#0x1a
09b0ca  mov r1,r13
09b0cc  movb [r12+#0xcde7],RL1
09b0d0  add r12,#0x1
09b0d2  cmp r12,#0x4
09b0d4  jmpr cc_C,0x09b0b2
09b0d6  rets
*/
