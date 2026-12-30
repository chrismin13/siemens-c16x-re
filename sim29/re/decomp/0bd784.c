// obd_pid_read_scale @ 0bd784  (188 bytes)

/* Reads live PID RAM variable from descriptor table 0x92FEC (type table 0x92AAA) and scales via
   0b23d8 -> 0xCDD4 */

undefined2 obd_pid_read_scale(ushort param_1)

{
  char cVar1;
  undefined2 uVar2;
  
  v_obd_scale_out = 0;
  cVar1 = *(char *)((uint3)((ushort)*(byte *)((uint3)((param_1 & 0xff) * 4 + 0x6fee & 0x3fff) +
                                             0xf0000) * 10) + 0x92aaa);
  if (cVar1 == '\0') {
    DAT_00cdd2._0_1_ =
         *(undefined1 *)
          ((uint3)(*(ushort *)((uint3)((param_1 & 0xff) << 2) + 0x92fec) & 0x3fff) + 0xf0000);
  }
  else if (cVar1 == '\x01') {
    DAT_00cdd2._0_1_ =
         *(undefined1 *)
          ((uint3)(*(ushort *)((uint3)((param_1 & 0xff) << 2) + 0x92fec) & 0x3fff) + 0xf0000);
  }
  else if (cVar1 == '\x02') {
    DAT_00cdd2 = *(undefined2 *)
                  ((uint3)(*(ushort *)((uint3)((param_1 & 0xff) << 2) + 0x92fec) & 0x3fff) + 0xf0000
                  );
  }
  else if (cVar1 == '\x03') {
    DAT_00cdd2 = *(undefined2 *)
                  ((uint3)(*(ushort *)((uint3)((param_1 & 0xff) << 2) + 0x92fec) & 0x3fff) + 0xf0000
                  );
  }
  else {
    DAT_00cdd2._0_1_ =
         *(undefined1 *)
          ((uint3)(*(ushort *)((uint3)((param_1 & 0xff) << 2) + 0x92fec) & 0x3fff) + 0xf0000);
  }
  uVar2 = DAT_00cdd2;
  diag_pid_scale(uVar2,0xcdd0,*(undefined1 *)((uint3)((param_1 & 0xff) << 2) + 0x92fee));
  uVar2 = v_obd_scale_out;
  DAT_00cdd4 = uVar2;
  return 0xcdd4;
}


/* ---- disassembly ----
0bd784  mov [-r0],r8
0bd786  mov [-r0],r7
0bd788  mov [-r0],r6
0bd78a  mov r8,r12
0bd78c  mov 0xcdd0,0xff1c
0bd790  mov r4,#0x6fee
0bd794  mov r5,r8
0bd796  movbz r5,RL5
0bd798  shl r5,#0x2
0bd79a  add r4,r5
0bd79c  movb RL6,[r4]
0bd79e  movbz r4,RL6
0bd7a0  mov r5,r4
0bd7a2  shl r5,#0x2
0bd7a4  add r5,r4
0bd7a6  shl r5,#0x1
0bd7a8  movb RL7,[r5+#0x6aaa]
0bd7ac  cmpb RL7,#0x0
0bd7ae  jmpr cc_EQ,0x0bd7be
0bd7b0  cmpb RL7,#0x1
0bd7b2  jmpr cc_EQ,0x0bd7ce
0bd7b4  cmpb RL7,#0x2
0bd7b6  jmpr cc_EQ,0x0bd7de
0bd7b8  cmpb RL7,#0x3
0bd7ba  jmpr cc_EQ,0x0bd7ee
0bd7bc  jmpr cc_UC,0x0bd7fe
0bd7be  LAB_0bd7be: mov r4,r8
0bd7c0  movbz r4,RL4
0bd7c2  shl r4,#0x2
0bd7c4  mov r5,[r4+#0x6fec]
0bd7c8  movb 0xcdd2,[r5]
0bd7cc  jmpr cc_UC,0x0bd80c
0bd7ce  LAB_0bd7ce: mov r4,r8
0bd7d0  movbz r4,RL4
0bd7d2  shl r4,#0x2
0bd7d4  mov r5,[r4+#0x6fec]
0bd7d8  movb 0xcdd2,[r5]
0bd7dc  jmpr cc_UC,0x0bd80c
0bd7de  LAB_0bd7de: mov r4,r8
0bd7e0  movbz r4,RL4
0bd7e2  shl r4,#0x2
0bd7e4  mov r5,[r4+#0x6fec]
0bd7e8  mov 0xcdd2,[r5]
0bd7ec  jmpr cc_UC,0x0bd80c
0bd7ee  LAB_0bd7ee: mov r4,r8
0bd7f0  movbz r4,RL4
0bd7f2  shl r4,#0x2
0bd7f4  mov r5,[r4+#0x6fec]
0bd7f8  mov 0xcdd2,[r5]
0bd7fc  jmpr cc_UC,0x0bd80c
0bd7fe  LAB_0bd7fe: mov r4,r8
0bd800  movbz r4,RL4
0bd802  shl r4,#0x2
0bd804  mov r5,[r4+#0x6fec]
0bd808  movb 0xcdd2,[r5]
0bd80c  LAB_0bd80c: mov r4,r8
0bd80e  movbz r4,RL4
0bd810  shl r4,#0x2
0bd812  movb RL5,[r4+#0x6fee]
0bd816  movbz r4,RL5
0bd818  mov [-r0],r4
0bd81a  mov r4,#0xcdd0
0bd81e  mov [-r0],r4
0bd820  mov r5,0xcdd2
0bd824  mov [-r0],r5
0bd826  calls 0x0b23d8
0bd82a  add r0,#0x6
0bd82c  mov r4,0xcdd0
0bd830  mov 0xcdd4,r4
0bd834  mov r4,#0xcdd4
0bd838  mov r6,[r0+]
0bd83a  mov r7,[r0+]
0bd83c  mov r8,[r0+]
0bd83e  rets
*/
