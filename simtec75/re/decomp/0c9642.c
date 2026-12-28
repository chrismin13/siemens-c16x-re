// obd_simcond_store_env @ 0c9642  (160 bytes)

/* copies/merges 4-byte failure envelope R13 into 6-byte similar-conditions record R12, sets flags
   (0x10 failed, 0x40 warmup, 0x80 low-fuel) and 80-warmup-cycle counter (0x50) at +5 */

void obd_simcond_store_env(ushort param_1,ushort param_2)

{
  byte bVar1;
  byte bVar2;
  
  bVar2 = *(byte *)((uint3)(param_1 + 4 & 0x3fff) + 0x70000);
  v_obd_dc_flags = v_obd_dc_flags & 0xffbf | ((bVar2 & 0x10) >> 4 ^ 1) << 6;
  if ((bVar2 & 0x13) == 0) {
    *(undefined1 *)((uint3)(param_1 + 2 & 0x3fff) + 0x70000) =
         *(undefined1 *)((uint3)(param_2 + 2 & 0x3fff) + 0x70000);
    *(undefined1 *)((uint3)(param_1 & 0x3fff) + 0x70000) =
         *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x70000);
    *(undefined1 *)((uint3)(param_1 + 3 & 0x3fff) + 0x70000) =
         *(undefined1 *)((uint3)(param_2 + 3 & 0x3fff) + 0x70000);
    *(undefined1 *)((uint3)(param_1 + 1 & 0x3fff) + 0x70000) =
         *(undefined1 *)((uint3)(param_2 + 1 & 0x3fff) + 0x70000);
    bVar1 = bVar2 | 0x10;
    if ((v_idle_revlim_flags & 0x8000) != 0) {
      bVar1 = bVar2 | 0x90;
    }
    bVar2 = bVar1;
    if ((v_eng_flags2 & 0x200) != 0) {
      bVar2 = bVar2 | 0x40;
    }
  }
  else if ((((bVar2 & 8) == 0) && ((bVar2 & 0x10) != 0)) && ((bVar2 & 3) == 1)) {
    if (*(byte *)((uint3)(param_1 + 2 & 0x3fff) + 0x70000) <
        *(byte *)((uint3)(param_2 + 2 & 0x3fff) + 0x70000)) {
      *(undefined1 *)((uint3)(param_1 + 2 & 0x3fff) + 0x70000) =
           *(undefined1 *)((uint3)(param_2 + 2 & 0x3fff) + 0x70000);
    }
    if (*(byte *)((uint3)(param_2 & 0x3fff) + 0x70000) <
        *(byte *)((uint3)(param_1 & 0x3fff) + 0x70000)) {
      *(undefined1 *)((uint3)(param_1 & 0x3fff) + 0x70000) =
           *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x70000);
    }
    if (*(byte *)((uint3)(param_1 + 3 & 0x3fff) + 0x70000) <
        *(byte *)((uint3)(param_2 + 3 & 0x3fff) + 0x70000)) {
      *(undefined1 *)((uint3)(param_1 + 3 & 0x3fff) + 0x70000) =
           *(undefined1 *)((uint3)(param_2 + 3 & 0x3fff) + 0x70000);
    }
    if (*(byte *)((uint3)(param_2 + 1 & 0x3fff) + 0x70000) <
        *(byte *)((uint3)(param_1 + 1 & 0x3fff) + 0x70000)) {
      *(undefined1 *)((uint3)(param_1 + 1 & 0x3fff) + 0x70000) =
           *(undefined1 *)((uint3)(param_2 + 1 & 0x3fff) + 0x70000);
    }
  }
  else {
    bVar2 = bVar2 | 0x10;
  }
  *(byte *)((uint3)(param_1 + 4 & 0x3fff) + 0x70000) = bVar2;
  *(undefined1 *)((uint3)(param_1 + 5 & 0x3fff) + 0x70000) = 0x50;
  PSW = PSW & 0xffbf | v_obd_dc_flags & 0x40;
  return;
}


/* ---- disassembly ----
0c9642  mov r2,r12
0c9644  add r2,#0x4
0c9646  movb RL1,[r2]
0c9648  bmovn 0xfd60.0x6,r1.0x4
0c964c  movb RL3,RL1
0c964e  and r3,#0x13
0c9652  jmpr cc_EQ,0x0c96aa
0c9654  jb r1.0x3,0x0c96a6
0c9658  jnb r1.0x4,0x0c96a6
0c965c  movb RL3,RL1
0c965e  and r3,#0x3
0c9660  cmp r3,#0x1
0c9662  jmpr cc_NE,0x0c96a6
0c9664  mov r14,r12
0c9666  add r14,#0x2
0c9668  movb RL3,[r14]
0c966a  mov r15,r13
0c966c  add r15,#0x2
0c966e  movb RL4,[r15]
0c9670  cmpb RL3,RL4
0c9672  jmpr cc_NC,0x0c9676
0c9674  movb [r14],[r15]
0c9676  LAB_0c9676: movb RL3,[r12]
0c9678  movb RL4,[r13]
0c967a  cmpb RL3,RL4
0c967c  jmpr cc_ULE,0x0c9680
0c967e  movb [r12],[r13]
0c9680  LAB_0c9680: mov r14,r12
0c9682  add r14,#0x3
0c9684  movb RL3,[r14]
0c9686  mov r15,r13
0c9688  add r15,#0x3
0c968a  movb RL4,[r15]
0c968c  cmpb RL3,RL4
0c968e  jmpr cc_NC,0x0c9692
0c9690  movb [r14],[r15]
0c9692  LAB_0c9692: mov r14,r12
0c9694  add r14,#0x1
0c9696  movb RL3,[r14]
0c9698  mov r15,r13
0c969a  add r15,#0x1
0c969c  movb RL4,[r15]
0c969e  cmpb RL3,RL4
0c96a0  jmpr cc_ULE,0x0c96d2
0c96a2  movb [r14],[r15]
0c96a4  jmpr cc_UC,0x0c96d2
0c96a6  LAB_0c96a6: bset r1.0x4
0c96a8  jmpr cc_UC,0x0c96d2
0c96aa  LAB_0c96aa: movb RL3,[r13+#0x2]
0c96ae  movb [r12+#0x2],RL3
0c96b2  movb [r12],[r13]
0c96b4  movb RL3,[r13+#0x3]
0c96b8  movb [r12+#0x3],RL3
0c96bc  movb RL3,[r13+#0x1]
0c96c0  movb [r12+#0x1],RL3
0c96c4  bset r1.0x4
0c96c6  jnb 0xfd5e.0xf,0x0c96cc
0c96ca  bset r1.0x7
0c96cc  LAB_0c96cc: jnb 0xfdc2.0x9,0x0c96d2
0c96d0  bset r1.0x6
0c96d2  LAB_0c96d2: movb [r2],RL1
0c96d4  movb RL1,#0x50
0c96d8  movb [r12+#0x5],RL1
0c96dc  bmov 0xff10.0x6,0xfd60.0x6
0c96e0  rets
*/
