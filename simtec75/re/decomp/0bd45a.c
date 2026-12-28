// cam_capture_init @ 0bd45a  (208 bytes)

/* zeroes controller state +0x2a..+0x7d and sets up cam capture regs for intake (0xD40C) / exhaust
   (0xD540) */

void cam_capture_init(void)

{
  short sVar1;
  
  sVar1 = v_cam_struct_ptr;
  *(undefined1 *)((uint3)(v_cam_struct_ptr + 0x6aU & 0x3fff) + 0x70000) = 0;
  *(undefined2 *)((uint3)(sVar1 + 0x3cU & 0x3fff) + 0x70000) = 0;
  *(undefined2 *)((uint3)(sVar1 + 0x3aU & 0x3fff) + 0x70000) = 0;
  *(undefined2 *)((uint3)(sVar1 + 0x54U & 0x3fff) + 0x70000) = 0;
  *(undefined2 *)((uint3)(sVar1 + 0x5cU & 0x3fff) + 0x70000) = 0;
  *(undefined2 *)((uint3)(sVar1 + 0x58U & 0x3fff) + 0x70000) = 0;
  *(undefined2 *)((uint3)(sVar1 + 0x52U & 0x3fff) + 0x70000) = 0;
  *(undefined2 *)((uint3)(sVar1 + 0x4aU & 0x3fff) + 0x70000) = 0;
  *(undefined2 *)((uint3)(sVar1 + 0x50U & 0x3fff) + 0x70000) = 0;
  *(undefined2 *)((uint3)(sVar1 + 0x5eU & 0x3fff) + 0x70000) = 0;
  *(undefined2 *)((uint3)(sVar1 + 0x30U & 0x3fff) + 0x70000) = 0;
  *(undefined2 *)((uint3)(sVar1 + 0x2eU & 0x3fff) + 0x70000) = 0;
  *(undefined2 *)((uint3)(sVar1 + 0x48U & 0x3fff) + 0x70000) = 0;
  *(undefined2 *)((uint3)(sVar1 + 0x34U & 0x3fff) + 0x70000) = 0;
  *(undefined2 *)((uint3)(sVar1 + 0x32U & 0x3fff) + 0x70000) = 0;
  *(undefined2 *)((uint3)(sVar1 + 0x2cU & 0x3fff) + 0x70000) = 0;
  *(undefined2 *)((uint3)(sVar1 + 0x2aU & 0x3fff) + 0x70000) = 0;
  *(undefined2 *)((uint3)(sVar1 + 0x44U & 0x3fff) + 0x70000) = 0;
  *(undefined2 *)((uint3)(sVar1 + 0x3eU & 0x3fff) + 0x70000) = 0;
  *(undefined2 *)((uint3)(sVar1 + 0x40U & 0x3fff) + 0x70000) = 0;
  if (sVar1 == -0x2bf4) {
    __atomic(1);
    __atomic(1);
    CCM4 = CCM4 & 0xfff;
    DAT_00cddb = 0;
    DAT_00cddd = 1;
    __atomic(1);
    T5IC = 0xd5;
    DAT_00d444 = 1;
  }
  if (sVar1 == -0x2ac0) {
    __atomic(1);
    __atomic(1);
    CCM2 = CCM2 | 0xf0;
    DAT_00cde0 = 0;
    DAT_00cde2 = 1;
    __atomic(1);
    CC9IC = 0xd4;
    DAT_00d578 = 2;
  }
  v_idle_cl_flags = v_idle_cl_flags & 0xdfff;
  *(undefined1 *)((uint3)(sVar1 + 0x7dU & 0x3fff) + 0x70000) = 0;
  *(undefined1 *)((uint3)(sVar1 + 0x7cU & 0x3fff) + 0x70000) = 0;
  return;
}


/* ---- disassembly ----
0bd45a  mov [-r0],r8
0bd45c  mov r8,0xd676
0bd460  movb RL1,#0x0
0bd462  movb [r8+#0x6a],RL1
0bd466  mov r12,#0x0
0bd468  mov [r8+#0x3c],r12
0bd46c  mov [r8+#0x3a],r12
0bd470  mov [r8+#0x54],r12
0bd474  mov [r8+#0x5c],r12
0bd478  mov [r8+#0x58],r12
0bd47c  mov [r8+#0x52],r12
0bd480  mov [r8+#0x4a],r12
0bd484  mov [r8+#0x50],r12
0bd488  mov [r8+#0x5e],r12
0bd48c  mov r13,#0x0
0bd48e  mov r14,r8
0bd490  add r14,#0x2e
0bd494  mov [r14+#0x2],r13
0bd498  mov [r14],r12
0bd49a  mov [r8+#0x48],r12
0bd49e  mov r14,r12
0bd4a0  ashr r14,#0xf
0bd4a2  mov r15,r8
0bd4a4  add r15,#0x32
0bd4a8  mov [r15+#0x2],r14
0bd4ac  mov [r15],r12
0bd4ae  mov r15,r8
0bd4b0  add r15,#0x2a
0bd4b4  mov [r15+#0x2],r14
0bd4b8  mov [r15],r12
0bd4ba  mov [r8+#0x44],r12
0bd4be  mov [r8+#0x3e],r12
0bd4c2  mov [r8+#0x40],r12
0bd4c6  cmp r8,#0xd40c
0bd4ca  jmpr cc_NE,0x0bd4f2
0bd4cc  atomic #0x1
0bd4ce  atomic #0x1
0bd4d0  bfldh 0xff22,#0xf0,#0x0
0bd4d4  extr #0x1
0bd4d6  mov 0xff66,#0x0
0bd4da  movb 0xcddb,0xff1c
0bd4de  movb RL2,#0x1
0bd4e0  movb 0xcddd,RL2
0bd4e4  atomic #0x1
0bd4e6  extr #0x1
0bd4e8  mov 0xff66,#0xd5
0bd4ec  mov r14,#0x1
0bd4ee  mov 0xd444,r14
0bd4f2  LAB_0bd4f2: cmp r8,#0xd540
0bd4f6  jmpr cc_NE,0x0bd51a
0bd4f8  atomic #0x1
0bd4fa  atomic #0x1
0bd4fc  bfldl 0xff56,#0x0,#0xf0
0bd500  mov 0xff8a,#0x0
0bd504  movb 0xcde0,0xff1c
0bd508  movb RL1,#0x1
0bd50a  movb 0xcde2,RL1
0bd50e  atomic #0x1
0bd510  mov 0xff8a,#0xd4
0bd514  mov r12,#0x2
0bd516  mov 0xd578,r12
0bd51a  LAB_0bd51a: bclr 0xfd4e.0xd
0bd51c  movb RL1,#0x0
0bd51e  movb [r8+#0x7d],RL1
0bd522  movb [r8+#0x7c],RL1
0bd526  mov r8,[r0+]
0bd528  rets
*/
