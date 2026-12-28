// obd_m06_mid02_rear_o2 @ 0d6e72  (280 bytes)

/* WARNING: Removing unreachable block (ram,0x0d6f7a) */
/* Test results mode $06, test 02 = rear oxygen sensor. TID 88: sensor voltage during fuel cut
   (D6BA) against the highest allowed 7086a (61 = 298 mV). Zero until the check has run (FD52.6) */

undefined1 obd_m06_mid02_rear_o2(ushort param_1)

{
  undefined2 uVar1;
  
  *(undefined1 *)((uint3)(param_1 & 0x3fff) + 0x70000) = 2;
  *(undefined1 *)((uint3)(param_1 + 1 & 0x3fff) + 0x70000) = DAT_0726c4;
  *(undefined1 *)((uint3)(param_1 + 2 & 0x3fff) + 0x70000) = DAT_0726c5;
  if ((v_lam_oil_flags & 0x40) == 0) {
    *(undefined1 *)((uint3)(param_1 + 3 & 0x3fff) + 0x70000) = 0;
    *(undefined1 *)((uint3)(param_1 + 4 & 0x3fff) + 0x70000) = 0;
    *(undefined1 *)((uint3)(param_1 + 5 & 0x3fff) + 0x70000) = 0;
    *(undefined1 *)((uint3)(param_1 + 6 & 0x3fff) + 0x70000) = 0;
    *(undefined1 *)((uint3)(param_1 + 7 & 0x3fff) + 0x70000) = 0;
    *(undefined1 *)((uint3)(param_1 + 8 & 0x3fff) + 0x70000) = 0;
  }
  else {
    uVar1 = lib_mul_sat_u16(CONCAT11(*(undefined1 *)((uint3)(DAT_0726c6 & 0x3fff) + 0x70000),
                                     *(undefined1 *)((uint3)(DAT_0726c8 & 0x3fff) + 0x70000)),0x28);
    *(char *)((uint3)(param_1 + 3 & 0x3fff) + 0x70000) = (char)((ushort)uVar1 >> 8);
    *(char *)((uint3)(param_1 + 4 & 0x3fff) + 0x70000) = (char)uVar1;
    uVar1 = lib_mul_sat_u16(CONCAT11(*(undefined1 *)((uint3)(DAT_0726ca & 0x3fff) + 0x70000),
                                     *(undefined1 *)((uint3)(DAT_0726cc & 0x3fff) + 0x70000)),0x28);
    *(char *)((uint3)(param_1 + 5 & 0x3fff) + 0x70000) = (char)((ushort)uVar1 >> 8);
    *(char *)((uint3)(param_1 + 6 & 0x3fff) + 0x70000) = (char)uVar1;
    uVar1 = lib_mul_sat_u16(CONCAT11(*(undefined1 *)((uint3)(DAT_0726ce & 0x3fff) + 0x70000),
                                     *(undefined1 *)((uint3)(DAT_0726d0 & 0x3fff) + 0x70000)),0x28);
    *(char *)((uint3)(param_1 + 7 & 0x3fff) + 0x70000) = (char)((ushort)uVar1 >> 8);
    *(char *)((uint3)(param_1 + 8 & 0x3fff) + 0x70000) = (char)uVar1;
  }
  return 9;
}


/* ---- disassembly ----
0d6e72  mov [-r0],r9
0d6e74  mov [-r0],r8
0d6e76  mov [-r0],r7
0d6e78  mov [-r0],r6
0d6e7a  movb RL7,#0x0
0d6e7c  mov r9,#0x0
0d6e7e  LAB_0d6e7e: mov r8,#0xa6c4
0d6e82  mov r6,r9
0d6e84  shl r6,#0x3
0d6e86  sub r6,r9
0d6e88  shl r6,#0x1
0d6e8a  add r8,r6
0d6e8c  movb RL6,#0x2
0d6e8e  mov r13,r12
0d6e90  add r12,#0x1
0d6e92  movb [r13],RL6
0d6e94  mov r13,r12
0d6e96  add r12,#0x1
0d6e98  movb [r13],[r8]
0d6e9a  movb RL1,[r8+#0x1]
0d6e9e  mov r13,r12
0d6ea0  add r12,#0x1
0d6ea2  movb [r13],RL1
0d6ea4  jnb 0xfd52.0x6,0x0d6f4c
0d6ea8  mov r13,[r8+#0x2]
0d6eac  movb RL1,[r13]
0d6eae  movbz r6,RL1
0d6eb0  shl r6,#0x8
0d6eb2  mov r13,[r8+#0x4]
0d6eb6  movb RL1,[r13]
0d6eb8  movbz r13,RL1
0d6eba  or r6,r13
0d6ebc  mov [-r0],r12
0d6ebe  mov r12,r6
0d6ec0  mov r13,#0x28
0d6ec4  calls 0x0a4bfa
0d6ec8  mov r6,r4
0d6eca  mov r12,[r0+]
0d6ecc  mov r13,r6
0d6ece  shr r13,#0x8
0d6ed0  mov r1,r13
0d6ed2  mov r13,r12
0d6ed4  add r12,#0x1
0d6ed6  movb [r13],RL1
0d6ed8  mov r13,r12
0d6eda  add r12,#0x1
0d6edc  movb [r13],RL6
0d6ede  mov r13,[r8+#0x6]
0d6ee2  movb RL1,[r13]
0d6ee4  movbz r6,RL1
0d6ee6  shl r6,#0x8
0d6ee8  mov r13,[r8+#0x8]
0d6eec  movb RL1,[r13]
0d6eee  movbz r13,RL1
0d6ef0  or r6,r13
0d6ef2  mov [-r0],r12
0d6ef4  mov r12,r6
0d6ef6  mov r13,#0x28
0d6efa  calls 0x0a4bfa
0d6efe  mov r6,r4
0d6f00  mov r12,[r0+]
0d6f02  mov r13,r6
0d6f04  shr r13,#0x8
0d6f06  mov r1,r13
0d6f08  mov r13,r12
0d6f0a  add r12,#0x1
0d6f0c  movb [r13],RL1
0d6f0e  mov r13,r12
0d6f10  add r12,#0x1
0d6f12  movb [r13],RL6
0d6f14  mov r13,[r8+#0xa]
0d6f18  movb RL1,[r13]
0d6f1a  movbz r6,RL1
0d6f1c  shl r6,#0x8
0d6f1e  mov r13,[r8+#0xc]
0d6f22  movb RL1,[r13]
0d6f24  movbz r8,RL1
0d6f26  or r6,r8
0d6f28  mov r8,r12
0d6f2a  mov r12,r6
0d6f2c  mov r13,#0x28
0d6f30  calls 0x0a4bfa
0d6f34  mov r6,r4
0d6f36  mov r12,r8
0d6f38  mov r8,r6
0d6f3a  shr r8,#0x8
0d6f3c  mov r1,r8
0d6f3e  mov r8,r12
0d6f40  add r12,#0x1
0d6f42  movb [r8],RL1
0d6f44  mov r8,r12
0d6f46  add r12,#0x1
0d6f48  movb [r8],RL6
0d6f4a  jmpr cc_UC,0x0d6f72
0d6f4c  LAB_0d6f4c: movb RL6,#0x0
0d6f4e  mov r8,r12
0d6f50  add r12,#0x1
0d6f52  movb [r8],RL6
0d6f54  mov r8,r12
0d6f56  add r12,#0x1
0d6f58  movb [r8],RL6
0d6f5a  mov r8,r12
0d6f5c  add r12,#0x1
0d6f5e  movb [r8],RL6
0d6f60  mov r8,r12
0d6f62  add r12,#0x1
0d6f64  movb [r8],RL6
0d6f66  mov r8,r12
0d6f68  add r12,#0x1
0d6f6a  movb [r8],RL6
0d6f6c  mov r8,r12
0d6f6e  add r12,#0x1
0d6f70  movb [r8],RL6
0d6f72  LAB_0d6f72: addb RL7,#0x9
0d6f76  add r9,#0x1
0d6f78  cmp r9,#0x1
0d6f7a  jmpa cc_C,0x0d6e7e
0d6f7e  movb RL4,RL7
0d6f80  mov r6,[r0+]
0d6f82  mov r7,[r0+]
0d6f84  mov r8,[r0+]
0d6f86  mov r9,[r0+]
0d6f88  rets
*/
