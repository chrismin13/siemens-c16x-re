// diag_dpid_builder @ 0b8d00  (906 bytes)

/* task 0x75 (10 ms): builds up to 4 DPID frames/tick into ring 0xD0D3 from predefined table 0x915F6
   via diag_pid_read (0cc570); fast /10 (100 ms), slow /100 (1 s) */

void diag_dpid_builder(void)

{
  char cVar1;
  byte bVar2;
  byte bVar3;
  byte bVar4;
  short sVar5;
  
  bVar4 = 0;
  bVar3 = 0;
  do {
    if (((ushort)(v_dpid_flags & 0xf0) << (ushort)bVar3 & 0x80) != 0) {
      bVar4 = bVar4 + 1;
    }
    bVar3 = bVar3 + 1;
  } while (bVar3 < 4);
  v_dpid_flags = v_dpid_flags & 0xf0 | bVar4;
  if (bVar4 == 0) {
    DAT_00c8e2 = 0;
  }
  else {
    DAT_00c8e2 = (byte)(4 / bVar4);
  }
  if (((v_dpid_flags & 0xe0) != 0) || ((DAT_00fd48 & 0x2000) != 0)) {
    if (((v_dpid_flags & 0x20) != 0) && ((DAT_00c8e4 == '\0' && (bVar4 = 0, DAT_00c8e2 != 0)))) {
      do {
        if (DAT_00c8e7 == DAT_00c8ca) {
          v_dpid_flags = v_dpid_flags & 0xdf;
          DAT_00c8e7 = 0;
          bVar4 = DAT_00c8e2;
        }
        else {
          if (DAT_00d0d1 == 4) {
            DAT_00d0d1 = 0;
          }
          DAT_00c8e0 = (&v_dpid_oneshot)[DAT_00c8e7];
          sVar5 = (ushort)DAT_00d0d1 * 8 + -0x2f2c;
          *(char *)((uint3)((ushort)DAT_00d0d1 * 8 + 0xd0d3 & 0x3fff) + 0x70000) = DAT_00c8e0;
          DAT_00c8e1 = 0;
          bVar3 = 0;
          DAT_00c8df = '\a';
          cVar1 = cRam0915f6;
          while (DAT_00c8e0 != cVar1) {
            bVar3 = bVar3 + 1;
            cVar1 = *(char *)((uint3)bVar3 * 0x10 + 0x915f6);
          }
          do {
            bVar2 = diag_pid_read(*(undefined2 *)
                                   ((uint3)((ushort)DAT_00c8e1 * 2 + (ushort)bVar3 * 0x10) + 0x915f8
                                   ),sVar5,0xf7,0);
            DAT_00c8df = lib_sub_sat_u8(DAT_00c8df,bVar2);
            sVar5 = sVar5 + (ushort)bVar2;
            DAT_00c8e1 = DAT_00c8e1 + 1;
          } while (DAT_00c8df != '\0');
          DAT_00c8e7 = DAT_00c8e7 + 1;
          DAT_00d0d1 = DAT_00d0d1 + 1;
          DAT_00c8df = 0;
          if (DAT_00d0d1 == 4) {
            DAT_00d0d1 = 0;
          }
        }
        bVar4 = bVar4 + 1;
      } while (bVar4 < DAT_00c8e2);
    }
    DAT_00c8e4 = 1;
    if ((v_dpid_flags & 0x80) != 0) {
      DAT_00c8e8 = DAT_00c8e8 + 1;
      if (9 < DAT_00c8e8) {
        DAT_00c8e8 = 0;
        DAT_00fd48 = DAT_00fd48 | 0x200;
      }
      if (((DAT_00fd48 & 0x200) != 0) && (bVar4 = 0, DAT_00c8e2 != 0)) {
        do {
          if (DAT_00c8e6 == DAT_00c8c8) {
            DAT_00c8e6 = 0;
            DAT_00fd48 = DAT_00fd48 & 0xfdff;
            bVar4 = DAT_00c8e2;
          }
          else {
            if (DAT_00d0d1 == 4) {
              DAT_00d0d1 = 0;
            }
            DAT_00c8e0 = (&v_dpid_periodic)[DAT_00c8e6];
            sVar5 = (ushort)DAT_00d0d1 * 8 + -0x2f2c;
            *(char *)((uint3)((ushort)DAT_00d0d1 * 8 + 0xd0d3 & 0x3fff) + 0x70000) = DAT_00c8e0;
            DAT_00c8e1 = 0;
            bVar3 = 0;
            DAT_00c8df = '\a';
            cVar1 = cRam0915f6;
            while (DAT_00c8e0 != cVar1) {
              bVar3 = bVar3 + 1;
              cVar1 = *(char *)((uint3)bVar3 * 0x10 + 0x915f6);
            }
            do {
              bVar2 = diag_pid_read(*(undefined2 *)
                                     ((uint3)((ushort)DAT_00c8e1 * 2 + (ushort)bVar3 * 0x10) +
                                     0x915f8),sVar5,0xf7,0);
              DAT_00c8df = lib_sub_sat_u8(DAT_00c8df,bVar2);
              sVar5 = sVar5 + (ushort)bVar2;
              DAT_00c8e1 = DAT_00c8e1 + 1;
            } while (DAT_00c8df != '\0');
            DAT_00c8e6 = DAT_00c8e6 + 1;
            DAT_00d0d1 = DAT_00d0d1 + 1;
            DAT_00c8df = 0;
            if (DAT_00d0d1 == 4) {
              DAT_00d0d1 = 0;
            }
          }
          bVar4 = bVar4 + 1;
        } while (bVar4 < DAT_00c8e2);
      }
    }
    DAT_00c8e4 = 2;
    if ((v_dpid_flags & 0x40) != 0) {
      DAT_00c8e9 = DAT_00c8e9 + 1;
      if (99 < DAT_00c8e9) {
        DAT_00c8e9 = 0;
        DAT_00fd48 = DAT_00fd48 | 0x400;
      }
      if (((DAT_00fd48 & 0x400) != 0) && (bVar4 = 0, DAT_00c8e2 != 0)) {
        do {
          if (DAT_00c8e5 == DAT_00c8c9) {
            DAT_00c8e5 = 0xf;
            DAT_00fd48 = DAT_00fd48 & 0xfbff;
            bVar4 = DAT_00c8e2;
          }
          else {
            if (DAT_00d0d1 == 4) {
              DAT_00d0d1 = 0;
            }
            DAT_00c8e0 = (&v_dpid_periodic)[DAT_00c8e5];
            sVar5 = (ushort)DAT_00d0d1 * 8 + -0x2f2c;
            *(char *)((uint3)((ushort)DAT_00d0d1 * 8 + 0xd0d3 & 0x3fff) + 0x70000) = DAT_00c8e0;
            DAT_00c8e1 = 0;
            bVar3 = 0;
            DAT_00c8df = '\a';
            cVar1 = cRam0915f6;
            while (DAT_00c8e0 != cVar1) {
              bVar3 = bVar3 + 1;
              cVar1 = *(char *)((uint3)bVar3 * 0x10 + 0x915f6);
            }
            do {
              bVar2 = diag_pid_read(*(undefined2 *)
                                     ((uint3)((ushort)DAT_00c8e1 * 2 + (ushort)bVar3 * 0x10) +
                                     0x915f8),sVar5,0xf7,0);
              DAT_00c8df = lib_sub_sat_u8(DAT_00c8df,bVar2);
              sVar5 = sVar5 + (ushort)bVar2;
              DAT_00c8e1 = DAT_00c8e1 + 1;
            } while (DAT_00c8df != '\0');
            DAT_00c8e5 = DAT_00c8e5 - 1;
            DAT_00d0d1 = DAT_00d0d1 + 1;
            DAT_00c8df = 0;
            if (DAT_00d0d1 == 4) {
              DAT_00d0d1 = 0;
            }
          }
          bVar4 = bVar4 + 1;
        } while (bVar4 < DAT_00c8e2);
      }
    }
    DAT_00c8e4 = '\0';
    if ((DAT_00fd48 & 0x2000) != 0) {
      DAT_00fd48 = DAT_00fd48 & 0xdfff;
      if (DAT_00d0d1 == 4) {
        DAT_00d0d1 = 0;
      }
      bVar4 = 0;
      do {
        (&v_dpid_ring)[(ushort)bVar4 + (ushort)DAT_00d0d1 * 8] = 0;
        bVar4 = bVar4 + 1;
      } while (bVar4 < 8);
      DAT_00d0d1 = DAT_00d0d1 + 1;
      if (DAT_00d0d1 == 4) {
        DAT_00d0d1 = 0;
      }
    }
  }
  return;
}


/* ---- disassembly ----
0b8d00  mov [-r0],r8
0b8d02  mov [-r0],r7
0b8d04  mov [-r0],r6
0b8d06  movb RL2,0xd0d2
0b8d0a  andb RL2,#0xf0
0b8d0e  movb 0xc8e2,RL2
0b8d12  movb RL1,#0x0
0b8d14  movb RL6,#0x0
0b8d16  LAB_0b8d16: movbz r8,0xc8e2
0b8d1a  movbz r7,RL6
0b8d1c  shl r8,r7
0b8d1e  jnb r8.0x7,0x0b8d24
0b8d22  addb RL1,#0x1
0b8d24  LAB_0b8d24: addb RL6,#0x1
0b8d26  cmpb RL6,#0x4
0b8d28  jmpr cc_C,0x0b8d16
0b8d2a  orb RL2,RL1
0b8d2c  movb 0xd0d2,RL2
0b8d30  cmpb RL1,#0x0
0b8d32  jmpr cc_EQ,0x0b8d46
0b8d34  movbz r8,RL1
0b8d36  mov 0xfe0e,#0x4
0b8d3a  div r8
0b8d3c  mov r6,0xfe0e
0b8d40  movb 0xc8e2,RL6
0b8d44  jmpr cc_UC,0x0b8d4a
0b8d46  LAB_0b8d46: movb 0xc8e2,0xff1c
0b8d4a  LAB_0b8d4a: movb RL6,0xd0d2
0b8d4e  andb RL6,#0xe0
0b8d52  jmpr cc_NE,0x0b8d5c
0b8d54  jb 0xfd48.0xd,0x0b8d5c
0b8d58  jmpa cc_UC,0x0b9082
0b8d5c  LAB_0b8d5c: movb RL6,0xd0d2
0b8d60  jnb r6.0x5,0x0b8e46
0b8d64  movb RL7,0xc8e4
0b8d68  jmpa cc_NE,0x0b8e46
0b8d6c  movb RL6,#0x0
0b8d6e  movb RL1,#0x0
0b8d70  cmpb RL1,0xc8e2
0b8d74  jmpa cc_NC,0x0b8e46
0b8d78  LAB_0b8d78: movb RL7,0xc8e7
0b8d7c  cmpb RL7,0xc8ca
0b8d80  jmpr cc_NE,0x0b8d96
0b8d82  movb RL6,#0xdf
0b8d86  andb 0xd0d2,RL6
0b8d8a  movb 0xc8e7,0xff1c
0b8d8e  movb RL6,0xc8e2
0b8d92  jmpa cc_UC,0x0b8e3e
0b8d96  LAB_0b8d96: movb RL7,0xd0d1
0b8d9a  cmpb RL7,#0x4
0b8d9c  jmpr cc_NE,0x0b8da2
0b8d9e  movb 0xd0d1,0xff1c
0b8da2  LAB_0b8da2: movbz r7,0xd0d1
0b8da6  shl r7,#0x3
0b8da8  mov r8,#0xd0d3
0b8dac  add r8,r7
0b8dae  movbz r7,0xc8e7
0b8db2  movb RL1,[r7+#0xc8cb]
0b8db6  movb 0xc8e0,RL1
0b8dba  mov r7,r8
0b8dbc  add r8,#0x1
0b8dbe  movb [r7],0xc8e0
0b8dc2  movb 0xc8e1,0xff1c
0b8dc6  movb RL1,#0x0
0b8dc8  movb RL7,#0x7
0b8dca  movb 0xc8df,RL7
0b8dce  movb RL2,0xc8e0
0b8dd2  cmpb RL2,0x95f6
0b8dd6  jmpr cc_EQ,0x0b8de8
0b8dd8  LAB_0b8dd8: addb RL1,#0x1
0b8dda  movbz r7,RL1
0b8ddc  shl r7,#0x4
0b8dde  movb RL2,[r7+#0x95f6]
0b8de2  cmpb RL2,0xc8e0
0b8de6  jmpr cc_NE,0x0b8dd8
0b8de8  LAB_0b8de8: mov [-r0],r1
0b8dea  movbz r12,0xc8e1
0b8dee  shl r12,#0x1
0b8df0  movbz r13,RL1
0b8df2  shl r13,#0x4
0b8df4  add r12,r13
0b8df6  mov r13,r12
0b8df8  mov r12,[r13+#0x95f8]
0b8dfc  mov r13,r8
0b8dfe  mov r14,#0xf7
0b8e02  mov r15,#0x0
0b8e04  calls 0x0cc570
0b8e08  movb RL7,RL4
0b8e0a  mov r1,[r0+]
0b8e0c  mov [-r0],r1
0b8e0e  movbz r12,0xc8df
0b8e12  movbz r13,RL7
0b8e14  calls 0x0a4e94
0b8e18  movb 0xc8df,RL4
0b8e1c  mov r1,[r0+]
0b8e1e  movbz r7,RL7
0b8e20  add r8,r7
0b8e22  subb 0xc8e1,0xff1e
0b8e26  cmpb RL4,#0x0
0b8e28  jmpr cc_UGT,0x0b8de8
0b8e2a  subb 0xc8e7,0xff1e
0b8e2e  subb 0xd0d1,0xff1e
0b8e32  movb RL7,0xd0d1
0b8e36  cmpb RL7,#0x4
0b8e38  jmpr cc_NE,0x0b8e3e
0b8e3a  movb 0xd0d1,0xff1c
0b8e3e  LAB_0b8e3e: addb RL6,#0x1
0b8e40  cmpb RL6,0xc8e2
0b8e44  jmpr cc_C,0x0b8d78
0b8e46  LAB_0b8e46: movb RL6,#0x1
0b8e48  movb 0xc8e4,RL6
0b8e4c  movb RL7,0xd0d2
0b8e50  jb r7.0x7,0x0b8e58
0b8e54  jmpa cc_UC,0x0b8f44
0b8e58  LAB_0b8e58: subb 0xc8e8,0xff1e
0b8e5c  movb RL1,0xc8e8
0b8e60  cmpb RL1,#0xa
0b8e64  jmpr cc_C,0x0b8e6c
0b8e66  movb 0xc8e8,0xff1c
0b8e6a  bset 0xfd48.0x9
0b8e6c  LAB_0b8e6c: jnb 0xfd48.0x9,0x0b8f44
0b8e70  movb RL6,#0x0
0b8e72  movb RL7,#0x0
0b8e74  cmpb RL7,0xc8e2
0b8e78  jmpa cc_NC,0x0b8f44
0b8e7c  LAB_0b8e7c: movb RL7,0xc8e6
0b8e80  cmpb RL7,0xc8c8
0b8e84  jmpr cc_NE,0x0b8e94
0b8e86  movb 0xc8e6,0xff1c
0b8e8a  bclr 0xfd48.0x9
0b8e8c  movb RL6,0xc8e2
0b8e90  jmpa cc_UC,0x0b8f3c
0b8e94  LAB_0b8e94: movb RL7,0xd0d1
0b8e98  cmpb RL7,#0x4
0b8e9a  jmpr cc_NE,0x0b8ea0
0b8e9c  movb 0xd0d1,0xff1c
0b8ea0  LAB_0b8ea0: movbz r7,0xd0d1
0b8ea4  shl r7,#0x3
0b8ea6  mov r8,#0xd0d3
0b8eaa  add r8,r7
0b8eac  movbz r7,0xc8e6
0b8eb0  movb RL1,[r7+#0xc8b8]
0b8eb4  movb 0xc8e0,RL1
0b8eb8  mov r7,r8
0b8eba  add r8,#0x1
0b8ebc  movb [r7],0xc8e0
0b8ec0  movb 0xc8e1,0xff1c
0b8ec4  movb RL1,#0x0
0b8ec6  movb RL7,#0x7
0b8ec8  movb 0xc8df,RL7
0b8ecc  movb RL2,0xc8e0
0b8ed0  cmpb RL2,0x95f6
0b8ed4  jmpr cc_EQ,0x0b8ee6
0b8ed6  LAB_0b8ed6: addb RL1,#0x1
0b8ed8  movbz r7,RL1
0b8eda  shl r7,#0x4
0b8edc  movb RL2,[r7+#0x95f6]
0b8ee0  cmpb RL2,0xc8e0
0b8ee4  jmpr cc_NE,0x0b8ed6
0b8ee6  LAB_0b8ee6: mov [-r0],r1
0b8ee8  movbz r12,0xc8e1
0b8eec  shl r12,#0x1
0b8eee  movbz r13,RL1
0b8ef0  shl r13,#0x4
0b8ef2  add r12,r13
0b8ef4  mov r13,r12
0b8ef6  mov r12,[r13+#0x95f8]
0b8efa  mov r13,r8
0b8efc  mov r14,#0xf7
0b8f00  mov r15,#0x0
0b8f02  calls 0x0cc570
0b8f06  movb RL7,RL4
0b8f08  mov r1,[r0+]
0b8f0a  mov [-r0],r1
0b8f0c  movbz r12,0xc8df
0b8f10  movbz r13,RL7
0b8f12  calls 0x0a4e94
0b8f16  movb 0xc8df,RL4
0b8f1a  mov r1,[r0+]
0b8f1c  movbz r7,RL7
0b8f1e  add r8,r7
0b8f20  subb 0xc8e1,0xff1e
0b8f24  cmpb RL4,#0x0
0b8f26  jmpr cc_UGT,0x0b8ee6
0b8f28  subb 0xc8e6,0xff1e
0b8f2c  subb 0xd0d1,0xff1e
0b8f30  movb RL7,0xd0d1
0b8f34  cmpb RL7,#0x4
0b8f36  jmpr cc_NE,0x0b8f3c
0b8f38  movb 0xd0d1,0xff1c
0b8f3c  LAB_0b8f3c: addb RL6,#0x1
0b8f3e  cmpb RL6,0xc8e2
0b8f42  jmpr cc_C,0x0b8e7c
0b8f44  LAB_0b8f44: movb RL6,#0x2
0b8f46  movb 0xc8e4,RL6
0b8f4a  movb RL7,0xd0d2
0b8f4e  jb r7.0x6,0x0b8f56
0b8f52  jmpa cc_UC,0x0b9044
0b8f56  LAB_0b8f56: subb 0xc8e9,0xff1e
0b8f5a  movb RL1,0xc8e9
0b8f5e  cmpb RL1,#0x64
0b8f62  jmpr cc_C,0x0b8f6a
0b8f64  movb 0xc8e9,0xff1c
0b8f68  bset 0xfd48.0xa
0b8f6a  LAB_0b8f6a: jnb 0xfd48.0xa,0x0b9044
0b8f6e  movb RL6,#0x0
0b8f70  movb RL7,#0x0
0b8f72  cmpb RL7,0xc8e2
0b8f76  jmpa cc_NC,0x0b9044
0b8f7a  LAB_0b8f7a: movb RL7,0xc8e5
0b8f7e  cmpb RL7,0xc8c9
0b8f82  jmpr cc_NE,0x0b8f94
0b8f84  movb RL6,#0xf
0b8f86  movb 0xc8e5,RL6
0b8f8a  bclr 0xfd48.0xa
0b8f8c  movb RL6,0xc8e2
0b8f90  jmpa cc_UC,0x0b903c
0b8f94  LAB_0b8f94: movb RL7,0xd0d1
0b8f98  cmpb RL7,#0x4
0b8f9a  jmpr cc_NE,0x0b8fa0
0b8f9c  movb 0xd0d1,0xff1c
0b8fa0  LAB_0b8fa0: movbz r7,0xd0d1
0b8fa4  shl r7,#0x3
0b8fa6  mov r8,#0xd0d3
0b8faa  add r8,r7
0b8fac  movbz r7,0xc8e5
0b8fb0  movb RL1,[r7+#0xc8b8]
0b8fb4  movb 0xc8e0,RL1
0b8fb8  mov r7,r8
0b8fba  add r8,#0x1
0b8fbc  movb [r7],0xc8e0
0b8fc0  movb 0xc8e1,0xff1c
0b8fc4  movb RL1,#0x0
0b8fc6  movb RL7,#0x7
0b8fc8  movb 0xc8df,RL7
0b8fcc  movb RL2,0xc8e0
0b8fd0  cmpb RL2,0x95f6
0b8fd4  jmpr cc_EQ,0x0b8fe6
0b8fd6  LAB_0b8fd6: addb RL1,#0x1
0b8fd8  movbz r7,RL1
0b8fda  shl r7,#0x4
0b8fdc  movb RL2,[r7+#0x95f6]
0b8fe0  cmpb RL2,0xc8e0
0b8fe4  jmpr cc_NE,0x0b8fd6
0b8fe6  LAB_0b8fe6: mov [-r0],r1
0b8fe8  movbz r12,0xc8e1
0b8fec  shl r12,#0x1
0b8fee  movbz r13,RL1
0b8ff0  shl r13,#0x4
0b8ff2  add r12,r13
0b8ff4  mov r13,r12
0b8ff6  mov r12,[r13+#0x95f8]
0b8ffa  mov r13,r8
0b8ffc  mov r14,#0xf7
0b9000  mov r15,#0x0
0b9002  calls 0x0cc570
0b9006  movb RL7,RL4
0b9008  mov r1,[r0+]
0b900a  mov [-r0],r1
0b900c  movbz r12,0xc8df
0b9010  movbz r13,RL7
0b9012  calls 0x0a4e94
0b9016  movb 0xc8df,RL4
0b901a  mov r1,[r0+]
0b901c  movbz r7,RL7
0b901e  add r8,r7
0b9020  subb 0xc8e1,0xff1e
0b9024  cmpb RL4,#0x0
0b9026  jmpr cc_UGT,0x0b8fe6
0b9028  addb 0xc8e5,0xff1e
0b902c  subb 0xd0d1,0xff1e
0b9030  movb RL7,0xd0d1
0b9034  cmpb RL7,#0x4
0b9036  jmpr cc_NE,0x0b903c
0b9038  movb 0xd0d1,0xff1c
0b903c  LAB_0b903c: addb RL6,#0x1
0b903e  cmpb RL6,0xc8e2
0b9042  jmpr cc_C,0x0b8f7a
0b9044  LAB_0b9044: movb 0xc8e4,0xff1c
0b9048  jnb 0xfd48.0xd,0x0b9082
0b904c  bclr 0xfd48.0xd
0b904e  movb RL6,0xd0d1
0b9052  cmpb RL6,#0x4
0b9054  jmpr cc_NE,0x0b905a
0b9056  movb 0xd0d1,0xff1c
0b905a  LAB_0b905a: movb RL6,#0x0
0b905c  LAB_0b905c: movb RL7,#0x0
0b905e  movbz r8,0xd0d1
0b9062  shl r8,#0x3
0b9064  movbz r12,RL6
0b9066  add r12,r8
0b9068  movb [r12+#0xd0d3],RL7
0b906c  addb RL6,#0x1
0b906e  cmpb RL6,#0x7
0b9070  jmpr cc_ULE,0x0b905c
0b9072  subb 0xd0d1,0xff1e
0b9076  movb RL6,0xd0d1
0b907a  cmpb RL6,#0x4
0b907c  jmpr cc_NE,0x0b9082
0b907e  movb 0xd0d1,0xff1c
0b9082  LAB_0b9082: mov r6,[r0+]
0b9084  mov r7,[r0+]
0b9086  mov r8,[r0+]
0b9088  rets
*/
