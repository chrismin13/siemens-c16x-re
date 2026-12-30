// obd_fault_pass_reset @ 0b15ae  (86 bytes)

/* Clears active/symptom/tested/healed bits (& 0xFCE0) for fault ID and calls 0b050c(id,0) (called
   by fuel/O2 monitors 0ce32e/0ce36e/0ce394) */

void obd_fault_pass_reset(short param_1)

{
  ushort uVar1;
  
  uVar1 = v_ign_flags_a;
  if ((uVar1 & 4) == 0) {
    uVar1 = param_1 * 10 + 0x631c;
    *(ushort *)((uint3)(*(ushort *)((uint3)(uVar1 & 0x3fff) + 0xf0000) & 0x3fff) + 0xf0000) =
         *(ushort *)((uint3)(*(ushort *)((uint3)(uVar1 & 0x3fff) + 0xf0000) & 0x3fff) + 0xf0000) &
         0xfce0;
    obd_fault_slot_dispatch(param_1,0);
  }
  uVar1 = PSW;
  PSW = uVar1 & 0xffbf;
  return;
}


/* ---- disassembly ----
0b15ae  mov [-r0],r9
0b15b0  mov [-r0],r6
0b15b2  sub r0,#0x2
0b15b4  mov r9,r12
0b15b6  jb 0xfd38.0x2,0x0b15fa
0b15ba  mov r1,#0x631c
0b15be  mov r4,r9
0b15c0  shl r4,#0x2
0b15c2  add r4,r9
0b15c4  shl r4,#0x1
0b15c6  add r1,r4
0b15c8  mov r4,[r1]
0b15ca  mov [r0],[r4]
0b15cc  movb RL6,#0x0
0b15ce  mov r5,[r0]
0b15d0  and r5,#0xfdff
0b15d4  mov [r0],r5
0b15d6  mov r4,[r0]
0b15d8  and r4,#0xffef
0b15dc  mov [r0],r4
0b15de  mov r5,[r0]
0b15e0  and r5,#0xfff0
0b15e4  mov [r0],r5
0b15e6  mov r4,[r0]
0b15e8  and r4,#0xfeff
0b15ec  mov [r0],r4
0b15ee  mov r5,[r1]
0b15f0  mov [r5],[r0]
0b15f2  mov r12,r9
0b15f4  movbz r13,RL6
0b15f6  calls 0x0b050c
0b15fa  LAB_0b15fa: bclr 0xff10.0x6
0b15fc  add r0,#0x2
0b15fe  mov r6,[r0+]
0b1600  mov r9,[r0+]
0b1602  rets
*/
