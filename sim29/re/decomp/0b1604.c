// obd_fault_pass_reset_cnt @ 0b1604  (94 bytes)

/* Same as 0b15ae plus clears fail_cnt (+3)=0 before calling 0b050c(id,0) [unused] */

void obd_fault_pass_reset_cnt(short param_1)

{
  ushort uVar1;
  ushort uVar2;
  
  uVar1 = v_ign_flags_a;
  if ((uVar1 & 4) == 0) {
    uVar2 = param_1 * 10 + 0x631c;
    uVar1 = *(ushort *)((uint3)(*(ushort *)((uint3)(uVar2 & 0x3fff) + 0xf0000) & 0x3fff) + 0xf0000);
    *(undefined1 *)((uint3)(*(short *)((uint3)(uVar2 & 0x3fff) + 0xf0000) + 3U & 0x3fff) + 0xf0000)
         = 0;
    *(ushort *)((uint3)(*(ushort *)((uint3)(uVar2 & 0x3fff) + 0xf0000) & 0x3fff) + 0xf0000) =
         uVar1 & 0xfce0;
    obd_fault_slot_dispatch(param_1,0);
  }
  uVar1 = PSW;
  PSW = uVar1 & 0xffbf;
  return;
}


/* ---- disassembly ----
0b1604  mov [-r0],r9
0b1606  mov [-r0],r6
0b1608  sub r0,#0x2
0b160a  mov r9,r12
0b160c  jb 0xfd38.0x2,0x0b1658
0b1610  mov r1,#0x631c
0b1614  mov r4,r9
0b1616  shl r4,#0x2
0b1618  add r4,r9
0b161a  shl r4,#0x1
0b161c  add r1,r4
0b161e  mov r4,[r1]
0b1620  mov [r0],[r4]
0b1622  movb RL6,#0x0
0b1624  mov r5,[r0]
0b1626  and r5,#0xfdff
0b162a  mov [r0],r5
0b162c  mov r4,[r0]
0b162e  and r4,#0xffef
0b1632  mov [r0],r4
0b1634  mov r5,[r0]
0b1636  and r5,#0xfff0
0b163a  mov [r0],r5
0b163c  mov r4,[r0]
0b163e  and r4,#0xfeff
0b1642  mov [r0],r4
0b1644  movb RL4,#0x0
0b1646  mov r5,[r1]
0b1648  movb [r5+#0x3],RL4
0b164c  mov r4,[r1]
0b164e  mov [r4],[r0]
0b1650  mov r12,r9
0b1652  movbz r13,RL6
0b1654  calls 0x0b050c
0b1658  LAB_0b1658: bclr 0xff10.0x6
0b165a  add r0,#0x2
0b165c  mov r6,[r0+]
0b165e  mov r9,[r0+]
0b1660  rets
*/
