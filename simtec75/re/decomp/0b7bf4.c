// diag_svc_12 @ 0b7bf4  (824 bytes)

/* Tester service $12, read stored faults from the memory at 0xD1FA. 01: number of faults (C81A) and
   for each one its record number, code and symptom. 02 (with record number, code and symptom): the
   stored values of that fault, 8 items from table 0x90E90. FE (with record number): the same
   without checking the code, plus items 0002, 1927 and 1903. NRC 12 for a wrong length, 31 for a
   record that does not fit */

void diag_svc_12(void)

{
  undefined1 uVar1;
  undefined1 uVar2;
  byte bVar3;
  ushort uVar4;
  ushort uVar5;
  byte bVar6;
  char cVar7;
  ushort uVar8;
  
  uVar5 = DAT_00f424;
  cVar7 = *(char *)((uint3)(v_diag_req_ptr & 0x3fff) + 0x70000);
  if (cVar7 == '\x01') {
    if (v_diag_len == 2) {
      uVar4 = DAT_00f424 + 1;
      *(undefined1 *)((uint3)(DAT_00f424 & 0x3fff) + 0x70000) = 1;
      uVar5 = uVar5 + 2;
      *(undefined1 *)((uint3)(uVar4 & 0x3fff) + 0x70000) = 0;
      if (v_flt_count == 0) {
        v_diag_len = 3;
      }
      else {
        uVar4 = 0;
        if (v_flt_count != 0) {
          do {
            bVar6 = (char)uVar4 + 1;
            *(byte *)((uint3)(uVar5 & 0x3fff) + 0x70000) = bVar6;
            uVar4 = uVar4 << 5;
            *(undefined1 *)((uint3)(uVar5 + 1 & 0x3fff) + 0x70000) = (&DAT_00d206)[uVar4];
            uVar8 = uVar5 + 3;
            *(undefined1 *)((uint3)(uVar5 + 2 & 0x3fff) + 0x70000) = (&DAT_00d205)[uVar4];
            uVar5 = uVar5 + 4;
            *(undefined1 *)((uint3)(uVar8 & 0x3fff) + 0x70000) =
                 *(undefined1 *)((int3)&DAT_00d1fc + (uint3)uVar4 + 1);
            uVar4 = (ushort)bVar6;
          } while (bVar6 < v_flt_count);
        }
        v_diag_len = uVar4 * 4 + 3;
      }
      v_diag_nrc = 0;
      return;
    }
  }
  else if (cVar7 == '\x02') {
    if (v_diag_len == 6) {
      DAT_00c898 = *(byte *)((uint3)(v_diag_req_ptr + 1 & 0x3fff) + 0x70000);
      DAT_00c899 = *(char *)((uint3)(v_diag_req_ptr + 2 & 0x3fff) + 0x70000);
      DAT_00c89a = *(char *)((uint3)(v_diag_req_ptr + 3 & 0x3fff) + 0x70000);
      DAT_00c89b = *(undefined1 *)((uint3)(v_diag_req_ptr + 4 & 0x3fff) + 0x70000);
      DAT_00d342 = CONCAT11(DAT_00c899,DAT_00c89a);
      bVar6 = obd_dtc_to_fault_id();
      if (((bVar6 == 0xff) ||
          (*(char *)((int3)&DAT_00d1e4 + (uint3)DAT_00c898 * 0x20 + 1) != DAT_00c89a)) ||
         (*(char *)(&DAT_00d1e6 + (uint3)DAT_00c898 * 0x10) != DAT_00c899)) {
        v_diag_nrc = 0x31;
        return;
      }
      *(undefined1 *)((uint3)(uVar5 & 0x3fff) + 0x70000) = 2;
      *(byte *)((uint3)(uVar5 + 1 & 0x3fff) + 0x70000) = DAT_00c898;
      *(char *)((uint3)(uVar5 + 2 & 0x3fff) + 0x70000) = DAT_00c899;
      *(char *)((uint3)(uVar5 + 3 & 0x3fff) + 0x70000) = DAT_00c89a;
      uVar4 = uVar5 + 5;
      *(undefined1 *)((uint3)(uVar5 + 4 & 0x3fff) + 0x70000) = DAT_00c89b;
      uVar5 = 0;
      do {
        uVar8 = (ushort)bVar6 * 8 + 0x8e90;
        uVar1 = *(undefined1 *)
                 ((uint3)(*(short *)((uint3)(uVar8 & 0x3fff) + 0x70000) + 0x18 + uVar5 & 0x3fff) +
                 0x70000);
        uVar2 = *(undefined1 *)
                 ((uint3)(*(short *)((uint3)(uVar8 & 0x3fff) + 0x70000) + 0x20 + uVar5 & 0x3fff) +
                 0x70000);
        DAT_00d344 = CONCAT11(uVar1,uVar2);
        cVar7 = diag_pid_read(DAT_00d344,0xd346,2,0);
        v_diag_nrc = 0;
        if (cVar7 == '\x01') {
          *(undefined1 *)((uint3)(uVar4 & 0x3fff) + 0x70000) = uVar1;
          uVar8 = uVar4 + 2;
          *(undefined1 *)((uint3)(uVar4 + 1 & 0x3fff) + 0x70000) = uVar2;
LAB_0b7d96:
          uVar4 = uVar8 + 1;
          *(undefined1 *)((uint3)(uVar8 & 0x3fff) + 0x70000) =
               *(undefined1 *)((int3)&DAT_00d1ea + (uint3)(uVar5 * 2 + (ushort)DAT_00c898 * 0x20));
        }
        else if (cVar7 == '\x02') {
          *(undefined1 *)((uint3)(uVar4 & 0x3fff) + 0x70000) = uVar1;
          *(undefined1 *)((uint3)(uVar4 + 1 & 0x3fff) + 0x70000) = uVar2;
          uVar8 = uVar4 + 3;
          *(undefined1 *)((uint3)(uVar4 + 2 & 0x3fff) + 0x70000) =
               *(undefined1 *)
                ((int3)&DAT_00d1ea + (uint3)(uVar5 * 2 + (ushort)DAT_00c898 * 0x20) + 1);
          goto LAB_0b7d96;
        }
        bVar3 = (char)uVar5 + 1;
        uVar5 = (ushort)bVar3;
      } while (bVar3 < 8);
LAB_0b7f06:
      v_diag_len = (uVar4 - DAT_00f424) + 1;
      return;
    }
  }
  else if ((cVar7 == -2) && (v_diag_len == 3)) {
    DAT_00c898 = *(byte *)((uint3)(v_diag_req_ptr + 1 & 0x3fff) + 0x70000);
    uVar4 = DAT_00f424 + 1;
    *(undefined1 *)((uint3)(DAT_00f424 & 0x3fff) + 0x70000) = 0xfe;
    *(byte *)((uint3)(uVar4 & 0x3fff) + 0x70000) = DAT_00c898;
    if (DAT_00c898 == 0) {
      v_diag_nrc = 0x31;
      return;
    }
    if (v_flt_count < DAT_00c898) {
      v_diag_nrc = 0x31;
      return;
    }
    bVar6 = *(byte *)(&v_fuel_total + (uint3)DAT_00c898 * 0x10);
    *(undefined1 *)((uint3)(uVar5 + 2 & 0x3fff) + 0x70000) = 0;
    *(undefined1 *)((uint3)(uVar5 + 3 & 0x3fff) + 0x70000) = 2;
    *(undefined1 *)((uint3)(uVar5 + 4 & 0x3fff) + 0x70000) =
         *(undefined1 *)(&DAT_00d1e6 + (uint3)DAT_00c898 * 0x10);
    *(undefined1 *)((uint3)(uVar5 + 5 & 0x3fff) + 0x70000) =
         *(undefined1 *)((int3)&DAT_00d1e4 + (uint3)DAT_00c898 * 0x20 + 1);
    *(undefined1 *)((uint3)(uVar5 + 6 & 0x3fff) + 0x70000) = 0x19;
    *(undefined1 *)((uint3)(uVar5 + 7 & 0x3fff) + 0x70000) = 0x27;
    *(undefined1 *)((uint3)(uVar5 + 8 & 0x3fff) + 0x70000) =
         *(undefined1 *)((int3)&DAT_00d1dc + (uint3)DAT_00c898 * 0x20 + 1);
    *(undefined1 *)((uint3)(uVar5 + 9 & 0x3fff) + 0x70000) = 0x19;
    *(undefined1 *)((uint3)(uVar5 + 10 & 0x3fff) + 0x70000) = 3;
    uVar4 = uVar5 + 0xc;
    *(undefined1 *)((uint3)(uVar5 + 0xb & 0x3fff) + 0x70000) =
         *(undefined1 *)(&v_fuel_total_div256 + (uint3)DAT_00c898 * 0x10);
    bVar3 = 0;
    do {
      uVar5 = (ushort)bVar6 * 8 + 0x8e90;
      uVar1 = *(undefined1 *)
               ((uint3)(*(short *)((uint3)(uVar5 & 0x3fff) + 0x70000) + 0x18 + (ushort)bVar3 &
                       0x3fff) + 0x70000);
      uVar2 = *(undefined1 *)
               ((uint3)(*(short *)((uint3)(uVar5 & 0x3fff) + 0x70000) + 0x20 + (ushort)bVar3 &
                       0x3fff) + 0x70000);
      DAT_00d344 = CONCAT11(uVar1,uVar2);
      cVar7 = diag_pid_read(DAT_00d344,0xd346,2,0);
      v_diag_nrc = 0;
      if (cVar7 == '\x01') {
        *(undefined1 *)((uint3)(uVar4 & 0x3fff) + 0x70000) = uVar1;
        uVar5 = uVar4 + 2;
        *(undefined1 *)((uint3)(uVar4 + 1 & 0x3fff) + 0x70000) = uVar2;
LAB_0b7ee8:
        uVar4 = uVar5 + 1;
        *(undefined1 *)((uint3)(uVar5 & 0x3fff) + 0x70000) =
             *(undefined1 *)
              ((int3)&DAT_00d1ea + (uint3)((ushort)bVar3 * 2 + (ushort)DAT_00c898 * 0x20));
      }
      else if (cVar7 == '\x02') {
        *(undefined1 *)((uint3)(uVar4 & 0x3fff) + 0x70000) = uVar1;
        *(undefined1 *)((uint3)(uVar4 + 1 & 0x3fff) + 0x70000) = uVar2;
        uVar5 = uVar4 + 3;
        *(undefined1 *)((uint3)(uVar4 + 2 & 0x3fff) + 0x70000) =
             *(undefined1 *)
              ((int3)&DAT_00d1ea + (uint3)((ushort)bVar3 * 2 + (ushort)DAT_00c898 * 0x20) + 1);
        goto LAB_0b7ee8;
      }
      bVar3 = bVar3 + 1;
    } while (bVar3 < 8);
    goto LAB_0b7f06;
  }
  v_diag_nrc = 0x12;
  return;
}


/* ---- disassembly ----
0b7bf4  mov [-r0],r8
0b7bf6  mov [-r0],r7
0b7bf8  mov [-r0],r6
0b7bfa  mov r12,0xf422
0b7bfe  mov r8,0xf424
0b7c02  movb RL1,[r12+]
0b7c04  cmpb RL1,#0x1
0b7c06  jmpr cc_EQ,0x0b7c1a
0b7c08  cmpb RL1,#0x2
0b7c0a  jmpa cc_EQ,0x0b7c90
0b7c0e  cmpb RL1,#0xfe
0b7c12  jmpa cc_EQ,0x0b7db8
0b7c16  jmpa cc_UC,0x0b7f1c
0b7c1a  LAB_0b7c1a: mov r6,0xf428
0b7c1e  cmp r6,#0x2
0b7c20  jmpa cc_NE,0x0b7f1c
0b7c24  movb RL7,#0x1
0b7c26  mov r12,r8
0b7c28  add r8,#0x1
0b7c2a  movb [r12],RL7
0b7c2c  movb RL6,#0x0
0b7c2e  mov r12,r8
0b7c30  add r8,#0x1
0b7c32  movb [r12],RL6
0b7c34  movb RL1,0xc81a
0b7c38  jmpr cc_EQ,0x0b7c82
0b7c3a  movb RL3,RL6
0b7c3c  cmpb RL6,0xc81a
0b7c40  jmpr cc_NC,0x0b7c76
0b7c42  LAB_0b7c42: movb RL1,RL3
0b7c44  addb RL1,#0x1
0b7c46  mov r6,r8
0b7c48  add r8,#0x1
0b7c4a  movb [r6],RL1
0b7c4c  movbz r12,RL3
0b7c4e  shl r12,#0x5
0b7c50  movb RL6,[r12+#0xd206]
0b7c54  mov r7,r8
0b7c56  add r8,#0x1
0b7c58  movb [r7],RL6
0b7c5a  movb RL6,[r12+#0xd205]
0b7c5e  mov r7,r8
0b7c60  add r8,#0x1
0b7c62  movb [r7],RL6
0b7c64  movb RL6,[r12+#0xd1fd]
0b7c68  mov r7,r8
0b7c6a  add r8,#0x1
0b7c6c  movb [r7],RL6
0b7c6e  movb RL3,RL1
0b7c70  cmpb RL3,0xc81a
0b7c74  jmpr cc_C,0x0b7c42
0b7c76  LAB_0b7c76: movbz r8,RL3
0b7c78  shl r8,#0x2
0b7c7a  add r8,#0x3
0b7c7c  mov 0xf428,r8
0b7c80  jmpr cc_UC,0x0b7c88
0b7c82  LAB_0b7c82: mov r8,#0x3
0b7c84  mov 0xf428,r8
0b7c88  LAB_0b7c88: movb 0xf435,0xff1c
0b7c8c  jmpa cc_UC,0x0b7f24
0b7c90  LAB_0b7c90: mov r6,0xf428
0b7c94  cmp r6,#0x6
0b7c96  jmpa cc_NE,0x0b7f1c
0b7c9a  movb RL7,[r12+]
0b7c9c  movb 0xc898,RL7
0b7ca0  movb RL1,[r12+]
0b7ca2  movb 0xc899,RL1
0b7ca6  movb RL2,[r12+]
0b7ca8  movb 0xc89a,RL2
0b7cac  movb 0xc89b,[r12]
0b7cb0  movbz r12,RL1
0b7cb2  shl r12,#0x8
0b7cb4  movbz r13,RL2
0b7cb6  or r12,r13
0b7cb8  mov 0xd342,r12
0b7cbc  calls 0x0b74fc
0b7cc0  movb RL6,RL4
0b7cc2  cmpb RL6,#0xff
0b7cc6  jmpa cc_EQ,0x0b7f12
0b7cca  movbz r12,0xc898
0b7cce  shl r12,#0x5
0b7cd0  movb RL7,[r12+#0xd1e5]
0b7cd4  cmpb RL7,0xc89a
0b7cd8  jmpa cc_NE,0x0b7f12
0b7cdc  movb RL7,[r12+#0xd1e6]
0b7ce0  cmpb RL7,0xc899
0b7ce4  jmpa cc_NE,0x0b7f12
0b7ce8  movb RL7,#0x2
0b7cea  mov r12,r8
0b7cec  add r8,#0x1
0b7cee  movb [r12],RL7
0b7cf0  mov r12,r8
0b7cf2  add r8,#0x1
0b7cf4  movb [r12],0xc898
0b7cf8  mov r12,r8
0b7cfa  add r8,#0x1
0b7cfc  movb [r12],0xc899
0b7d00  mov r12,r8
0b7d02  add r8,#0x1
0b7d04  movb [r12],0xc89a
0b7d08  mov r12,r8
0b7d0a  add r8,#0x1
0b7d0c  movb [r12],0xc89b
0b7d10  movb RL3,#0x0
0b7d12  LAB_0b7d12: mov r12,#0x8e90
0b7d16  movbz r7,RL6
0b7d18  shl r7,#0x3
0b7d1a  add r12,r7
0b7d1c  mov r7,[r12]
0b7d1e  add r7,#0x18
0b7d22  movbz r13,RL3
0b7d24  add r7,r13
0b7d26  movb RL2,[r7]
0b7d28  mov r7,[r12]
0b7d2a  add r7,#0x20
0b7d2e  add r7,r13
0b7d30  movb RL1,[r7]
0b7d32  movbz r7,RL2
0b7d34  shl r7,#0x8
0b7d36  movbz r12,RL1
0b7d38  or r7,r12
0b7d3a  mov 0xd344,r7
0b7d3e  mov [-r0],r2
0b7d40  mov [-r0],r3
0b7d42  mov [-r0],r1
0b7d44  mov r12,r7
0b7d46  mov r13,#0xd346
0b7d4a  mov r14,#0x2
0b7d4c  mov r15,#0x0
0b7d4e  calls 0x0cc570
0b7d52  movb RL7,RL4
0b7d54  mov r1,[r0+]
0b7d56  mov r3,[r0+]
0b7d58  mov r2,[r0+]
0b7d5a  movb 0xf435,0xff1c
0b7d5e  cmpb RL7,#0x1
0b7d60  jmpr cc_EQ,0x0b7d8a
0b7d62  cmpb RL7,#0x2
0b7d64  jmpr cc_NE,0x0b7dac
0b7d66  mov r7,r8
0b7d68  add r8,#0x1
0b7d6a  movb [r7],RL2
0b7d6c  mov r7,r8
0b7d6e  add r8,#0x1
0b7d70  movb [r7],RL1
0b7d72  movbz r7,RL3
0b7d74  shl r7,#0x1
0b7d76  movbz r12,0xc898
0b7d7a  shl r12,#0x5
0b7d7c  add r7,r12
0b7d7e  movb RL1,[r7+#0xd1eb]
0b7d82  mov r7,r8
0b7d84  add r8,#0x1
0b7d86  movb [r7],RL1
0b7d88  jmpr cc_UC,0x0b7d96
0b7d8a  LAB_0b7d8a: mov r7,r8
0b7d8c  add r8,#0x1
0b7d8e  movb [r7],RL2
0b7d90  mov r7,r8
0b7d92  add r8,#0x1
0b7d94  movb [r7],RL1
0b7d96  LAB_0b7d96: movbz r7,RL3
0b7d98  shl r7,#0x1
0b7d9a  movbz r12,0xc898
0b7d9e  shl r12,#0x5
0b7da0  add r7,r12
0b7da2  movb RL1,[r7+#0xd1ea]
0b7da6  mov r7,r8
0b7da8  add r8,#0x1
0b7daa  movb [r7],RL1
0b7dac  LAB_0b7dac: addb RL3,#0x1
0b7dae  cmpb RL3,#0x8
0b7db2  jmpr cc_C,0x0b7d12
0b7db4  jmpa cc_UC,0x0b7f06
0b7db8  LAB_0b7db8: mov r6,0xf428
0b7dbc  cmp r6,#0x3
0b7dbe  jmpa cc_NE,0x0b7f1c
0b7dc2  movb 0xc898,[r12]
0b7dc6  movb RL7,#0xfe
0b7dca  mov r12,r8
0b7dcc  add r8,#0x1
0b7dce  movb [r12],RL7
0b7dd0  mov r6,r8
0b7dd2  add r8,#0x1
0b7dd4  movb [r6],0xc898
0b7dd8  movb RL6,0xc898
0b7ddc  jmpa cc_EQ,0x0b7f12
0b7de0  cmpb RL6,0xc81a
0b7de4  jmpa cc_UGT,0x0b7f12
0b7de8  movbz r12,RL6
0b7dea  shl r12,#0x5
0b7dec  movb RL6,[r12+#0xd1da]
0b7df0  movb RL1,#0x0
0b7df2  mov r12,r8
0b7df4  add r8,#0x1
0b7df6  movb [r12],RL1
0b7df8  movb RL2,#0x2
0b7dfa  mov r12,r8
0b7dfc  add r8,#0x1
0b7dfe  movb [r12],RL2
0b7e00  movbz r12,0xc898
0b7e04  shl r12,#0x5
0b7e06  movb RL3,[r12+#0xd1e6]
0b7e0a  mov r12,r8
0b7e0c  add r8,#0x1
0b7e0e  movb [r12],RL3
0b7e10  movbz r12,0xc898
0b7e14  shl r12,#0x5
0b7e16  movb RL3,[r12+#0xd1e5]
0b7e1a  mov r12,r8
0b7e1c  add r8,#0x1
0b7e1e  movb [r12],RL3
0b7e20  movb RL3,#0x19
0b7e24  mov r12,r8
0b7e26  add r8,#0x1
0b7e28  movb [r12],RL3
0b7e2a  movb RL4,#0x27
0b7e2e  mov r12,r8
0b7e30  add r8,#0x1
0b7e32  movb [r12],RL4
0b7e34  movbz r12,0xc898
0b7e38  shl r12,#0x5
0b7e3a  movb RL5,[r12+#0xd1dd]
0b7e3e  mov r12,r8
0b7e40  add r8,#0x1
0b7e42  movb [r12],RL5
0b7e44  mov r12,r8
0b7e46  add r8,#0x1
0b7e48  movb [r12],RL3
0b7e4a  movb RL5,#0x3
0b7e4c  mov r12,r8
0b7e4e  add r8,#0x1
0b7e50  movb [r12],RL5
0b7e52  movbz r12,0xc898
0b7e56  shl r12,#0x5
0b7e58  movb RL7,[r12+#0xd1de]
0b7e5c  mov r12,r8
0b7e5e  add r8,#0x1
0b7e60  movb [r12],RL7
0b7e62  movb RL3,RL1
0b7e64  LAB_0b7e64: mov r13,#0x8e90
0b7e68  movbz r7,RL6
0b7e6a  shl r7,#0x3
0b7e6c  add r13,r7
0b7e6e  mov r7,[r13]
0b7e70  add r7,#0x18
0b7e74  movbz r12,RL3
0b7e76  add r7,r12
0b7e78  movb RL2,[r7]
0b7e7a  mov r7,[r13]
0b7e7c  add r7,#0x20
0b7e80  add r7,r12
0b7e82  movb RL1,[r7]
0b7e84  movbz r7,RL2
0b7e86  shl r7,#0x8
0b7e88  movbz r12,RL1
0b7e8a  or r7,r12
0b7e8c  mov 0xd344,r7
0b7e90  mov [-r0],r2
0b7e92  mov [-r0],r3
0b7e94  mov [-r0],r1
0b7e96  mov r12,r7
0b7e98  mov r13,#0xd346
0b7e9c  mov r14,#0x2
0b7e9e  mov r15,#0x0
0b7ea0  calls 0x0cc570
0b7ea4  movb RL7,RL4
0b7ea6  mov r1,[r0+]
0b7ea8  mov r3,[r0+]
0b7eaa  mov r2,[r0+]
0b7eac  movb 0xf435,0xff1c
0b7eb0  cmpb RL7,#0x1
0b7eb2  jmpr cc_EQ,0x0b7edc
0b7eb4  cmpb RL7,#0x2
0b7eb6  jmpr cc_NE,0x0b7efe
0b7eb8  mov r7,r8
0b7eba  add r8,#0x1
0b7ebc  movb [r7],RL2
0b7ebe  mov r7,r8
0b7ec0  add r8,#0x1
0b7ec2  movb [r7],RL1
0b7ec4  movbz r7,RL3
0b7ec6  shl r7,#0x1
0b7ec8  movbz r12,0xc898
0b7ecc  shl r12,#0x5
0b7ece  add r7,r12
0b7ed0  movb RL1,[r7+#0xd1eb]
0b7ed4  mov r7,r8
0b7ed6  add r8,#0x1
0b7ed8  movb [r7],RL1
0b7eda  jmpr cc_UC,0x0b7ee8
0b7edc  LAB_0b7edc: mov r7,r8
0b7ede  add r8,#0x1
0b7ee0  movb [r7],RL2
0b7ee2  mov r7,r8
0b7ee4  add r8,#0x1
0b7ee6  movb [r7],RL1
0b7ee8  LAB_0b7ee8: movbz r7,RL3
0b7eea  shl r7,#0x1
0b7eec  movbz r12,0xc898
0b7ef0  shl r12,#0x5
0b7ef2  add r7,r12
0b7ef4  movb RL1,[r7+#0xd1ea]
0b7ef8  mov r7,r8
0b7efa  add r8,#0x1
0b7efc  movb [r7],RL1
0b7efe  LAB_0b7efe: addb RL3,#0x1
0b7f00  cmpb RL3,#0x8
0b7f04  jmpr cc_C,0x0b7e64
0b7f06  LAB_0b7f06: sub r8,0xf424
0b7f0a  add r8,#0x1
0b7f0c  mov 0xf428,r8
0b7f10  jmpr cc_UC,0x0b7f24
0b7f12  LAB_0b7f12: movb RL6,#0x31
0b7f16  movb 0xf435,RL6
0b7f1a  jmpr cc_UC,0x0b7f24
0b7f1c  LAB_0b7f1c: movb RL6,#0x12
0b7f20  movb 0xf435,RL6
0b7f24  LAB_0b7f24: mov r6,[r0+]
0b7f26  mov r7,[r0+]
0b7f28  mov r8,[r0+]
0b7f2a  rets
*/
