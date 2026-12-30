// can_nm_sm @ 0e5ac2  (662 bytes)

/* WARNING: Removing unreachable block (ram,0x0e5b90) */
/* WARNING: Removing unreachable block (ram,0x0e5b0a) */
/* WARNING: Removing unreachable block (ram,0x0e5c96) */
/* CAN1 bus-off / network management state machine (state 0xF9CE: 0 off, 0x20 on): manages TX queue
   / bus-off recovery timer 0xF802 (task 0x22) and error counter 0xF574 */

ushort can_nm_sm(ushort param_1)

{
  char cVar1;
  short sVar2;
  ushort uVar3;
  ushort uVar4;
  
  uVar4 = DAT_00f9ce;
  if (uVar4 == 0) {
    uVar4 = 0;
    if (*(char *)((uint3)(param_1 & 0x3fff) + 0xf0000) == '\x18') {
      DAT_00f9d4 = 0xf575;
      uVar4 = DAT_00f9d4;
      sVar2 = DAT_00f9d4;
      DAT_00f9d4 = sVar2 + 1;
      *(undefined1 *)((uint3)(uVar4 & 0x3fff) + 0xf0000) = 0;
      uVar4 = 0;
      DAT_00f9ce = 0x20;
    }
    else {
      DAT_00f574 = DAT_00f574 + '\x01';
    }
  }
  else if (uVar4 == 0x20) {
    cVar1 = *(char *)((uint3)(param_1 & 0x3fff) + 0xf0000);
    uVar4 = 0;
    if (cVar1 == '\x19') {
      DAT_00f9ce = 0;
    }
    else if (cVar1 == '\x16') {
      uVar4 = 0;
      if (*(char *)((uint3)(param_1 + 2 & 0x3fff) + 0xf0000) == '\0') {
        uVar4 = 0;
        DAT_00f9ce = 0x30;
      }
      else {
        DAT_00f574 = DAT_00f574 + '\x01';
      }
    }
    else if (cVar1 == '\x17') {
      DAT_00f9d4 = 0xf575;
      DAT_00f9d6 = param_1 + 2;
      uVar4 = DAT_00f9d6;
      sVar2 = DAT_00f9d6;
      DAT_00f9d6 = sVar2 + 1;
      uVar3 = DAT_00f9d4;
      sVar2 = DAT_00f9d4;
      DAT_00f9d4 = sVar2 + 1;
      *(undefined1 *)((uint3)(uVar3 & 0x3fff) + 0xf0000) =
           *(undefined1 *)((uint3)(uVar4 & 0x3fff) + 0xf0000);
    }
    else if (cVar1 == '\"') {
      cVar1 = *(char *)((uint3)(param_1 + 2 & 0x3fff) + 0xf0000);
      uVar4 = 0;
      if (cVar1 == '\x03') {
        can_nm_busoff_cb(3);
        DAT_00f9d0 = 0x32;
        uVar4 = can_drv_process(0xf9d0);
      }
      else if (cVar1 == '\0') {
        uVar4 = can_nm_busoff_cb(0);
      }
      else if (cVar1 == '\x02') {
        uVar4 = can_nm_busoff_cb(2);
      }
      else if (cVar1 == '\x01') {
        uVar4 = can_nm_busoff_cb(1);
      }
      else {
        DAT_00f574 = DAT_00f574 + '\x01';
      }
    }
    else if (cVar1 == '0') {
      if (((ushort)*(byte *)((uint3)(*(byte *)((uint3)(param_1 + 3 & 0x3fff) + 0xf0000) >> 3) +
                            0xf575) & 1 << (*(byte *)((uint3)(param_1 + 3 & 0x3fff) + 0xf0000) & 7))
          == 0) {
        uVar4 = 0;
      }
      else {
        uVar4 = can_nm_noop_cb();
      }
    }
    else {
      DAT_00f574 = DAT_00f574 + '\x01';
    }
  }
  else if (uVar4 == 0x30) {
    cVar1 = *(char *)((uint3)(param_1 & 0x3fff) + 0xf0000);
    uVar4 = 0;
    if (cVar1 == '\x19') {
      DAT_00f9ce = 0;
    }
    else if (cVar1 == '\x16') {
      uVar4 = 0;
      if (*(char *)((uint3)(param_1 + 2 & 0x3fff) + 0xf0000) == '\0') {
        uVar4 = 0;
        DAT_00f9ce = 0x20;
      }
      else {
        DAT_00f574 = DAT_00f574 + '\x01';
      }
    }
    else if (cVar1 == '\x17') {
      DAT_00f9d4 = 0xf575;
      DAT_00f9d6 = param_1 + 2;
      uVar4 = DAT_00f9d6;
      sVar2 = DAT_00f9d6;
      DAT_00f9d6 = sVar2 + 1;
      uVar3 = DAT_00f9d4;
      sVar2 = DAT_00f9d4;
      DAT_00f9d4 = sVar2 + 1;
      *(undefined1 *)((uint3)(uVar3 & 0x3fff) + 0xf0000) =
           *(undefined1 *)((uint3)(uVar4 & 0x3fff) + 0xf0000);
    }
    else if (cVar1 == '\"') {
      cVar1 = *(char *)((uint3)(param_1 + 2 & 0x3fff) + 0xf0000);
      uVar4 = 0;
      if (cVar1 == '\x03') {
        can_nm_busoff_cb(3);
        DAT_00f9d0 = 0x29;
        can_drv_process(0xf9d0);
        uVar4 = 0;
        DAT_00f802 = 10;
      }
      else if (cVar1 == '\0') {
        uVar4 = can_nm_busoff_cb(0);
      }
      else if (cVar1 == '\x02') {
        uVar4 = can_nm_busoff_cb(2);
      }
      else if (cVar1 == '\x01') {
        uVar4 = can_nm_busoff_cb(1);
      }
      else {
        DAT_00f574 = DAT_00f574 + '\x01';
      }
    }
    else if (cVar1 == '0') {
      if (((ushort)*(byte *)((uint3)(*(byte *)((uint3)(param_1 + 3 & 0x3fff) + 0xf0000) >> 3) +
                            0xf575) & 1 << (*(byte *)((uint3)(param_1 + 3 & 0x3fff) + 0xf0000) & 7))
          == 0) {
        uVar4 = 0;
      }
      else {
        uVar4 = can_nm_rx_ok_cb(*(undefined1 *)((uint3)(param_1 + 2 & 0x3fff) + 0xf0000));
      }
    }
    else if (cVar1 == '/') {
      if (((ushort)*(byte *)((uint3)(*(byte *)((uint3)(param_1 + 3 & 0x3fff) + 0xf0000) >> 3) +
                            0xf575) & 1 << (*(byte *)((uint3)(param_1 + 3 & 0x3fff) + 0xf0000) & 7))
          == 0) {
        uVar4 = 0;
      }
      else {
        uVar4 = can_nm_rx_timeout_cb(*(undefined1 *)((uint3)(param_1 + 2 & 0x3fff) + 0xf0000));
      }
    }
    else {
      DAT_00f574 = DAT_00f574 + '\x01';
    }
  }
  else {
    DAT_00f574 = DAT_00f574 + '\x01';
  }
  return uVar4 & 0xff00;
}


/* ---- disassembly ----
0e5ac2  mov [-r0],r9
0e5ac4  mov [-r0],r8
0e5ac6  mov [-r0],r6
0e5ac8  mov r8,r12
0e5aca  movb RL6,#0x0
0e5acc  mov r4,0xf9ce
0e5ad0  cmp r4,#0x0
0e5ad2  jmpr cc_EQ,0x0e5ae6
0e5ad4  cmp r4,#0x20
0e5ad8  jmpr cc_EQ,0x0e5b20
0e5ada  cmp r4,#0x30
0e5ade  jmpa cc_EQ,0x0e5c1e
0e5ae2  jmpa cc_UC,0x0e5d4a
0e5ae6  LAB_0e5ae6: movb RL4,[r8]
0e5ae8  cmpb RL4,#0x18
0e5aec  jmpr cc_EQ,0x0e5af0
0e5aee  jmpr cc_UC,0x0e5b18
0e5af0  LAB_0e5af0: mov r4,#0xf575
0e5af4  mov 0xf9d4,r4
0e5af8  mov r9,#0x0
0e5afa  LAB_0e5afa: movb RL4,#0x0
0e5afc  mov r5,0xf9d4
0e5b00  sub 0xf9d4,0xff1e
0e5b04  movb [r5],RL4
0e5b06  add r9,#0x1
0e5b08  cmp r9,#0x1
0e5b0a  jmpr cc_C,0x0e5afa
0e5b0c  mov r4,#0x20
0e5b10  mov 0xf9ce,r4
0e5b14  jmpa cc_UC,0x0e5d4e
0e5b18  LAB_0e5b18: subb 0xf574,0xff1e
0e5b1c  jmpa cc_UC,0x0e5d4e
0e5b20  LAB_0e5b20: movb RL4,[r8]
0e5b22  cmpb RL4,#0x19
0e5b26  jmpr cc_EQ,0x0e5b42
0e5b28  cmpb RL4,#0x16
0e5b2c  jmpr cc_EQ,0x0e5b4a
0e5b2e  cmpb RL4,#0x17
0e5b32  jmpr cc_EQ,0x0e5b68
0e5b34  cmpb RL4,#0x22
0e5b38  jmpr cc_EQ,0x0e5b96
0e5b3a  cmpb RL4,#0x30
0e5b3e  jmpr cc_EQ,0x0e5bec
0e5b40  jmpr cc_UC,0x0e5c16
0e5b42  LAB_0e5b42: mov 0xf9ce,0xff1c
0e5b46  jmpa cc_UC,0x0e5d4e
0e5b4a  LAB_0e5b4a: movb RL4,[r8+#0x2]
0e5b4e  cmpb RL4,#0x0
0e5b50  jmpr cc_EQ,0x0e5b54
0e5b52  jmpr cc_UC,0x0e5b60
0e5b54  LAB_0e5b54: mov r4,#0x30
0e5b58  mov 0xf9ce,r4
0e5b5c  jmpa cc_UC,0x0e5d4e
0e5b60  LAB_0e5b60: subb 0xf574,0xff1e
0e5b64  jmpa cc_UC,0x0e5d4e
0e5b68  LAB_0e5b68: mov r4,#0xf575
0e5b6c  mov 0xf9d4,r4
0e5b70  mov r5,r8
0e5b72  add r5,#0x2
0e5b74  mov 0xf9d6,r5
0e5b78  mov r9,#0x0
0e5b7a  LAB_0e5b7a: mov r4,0xf9d6
0e5b7e  sub 0xf9d6,0xff1e
0e5b82  mov r5,0xf9d4
0e5b86  sub 0xf9d4,0xff1e
0e5b8a  movb [r5],[r4]
0e5b8c  add r9,#0x1
0e5b8e  cmp r9,#0x1
0e5b90  jmpr cc_C,0x0e5b7a
0e5b92  jmpa cc_UC,0x0e5d4e
0e5b96  LAB_0e5b96: movb RL4,[r8+#0x2]
0e5b9a  cmpb RL4,#0x3
0e5b9c  jmpr cc_EQ,0x0e5bac
0e5b9e  cmpb RL4,#0x0
0e5ba0  jmpr cc_EQ,0x0e5bc6
0e5ba2  cmpb RL4,#0x2
0e5ba4  jmpr cc_EQ,0x0e5bd0
0e5ba6  cmpb RL4,#0x1
0e5ba8  jmpr cc_EQ,0x0e5bda
0e5baa  jmpr cc_UC,0x0e5be4
0e5bac  LAB_0e5bac: mov r12,#0x3
0e5bae  calls 0x0a70fc
0e5bb2  movb RL4,#0x32
0e5bb6  movb 0xf9d0,RL4
0e5bba  mov r12,#0xf9d0
0e5bbe  calls 0x0e4e46
0e5bc2  jmpa cc_UC,0x0e5d4e
0e5bc6  LAB_0e5bc6: mov r12,#0x0
0e5bc8  calls 0x0a70fc
0e5bcc  jmpa cc_UC,0x0e5d4e
0e5bd0  LAB_0e5bd0: mov r12,#0x2
0e5bd2  calls 0x0a70fc
0e5bd6  jmpa cc_UC,0x0e5d4e
0e5bda  LAB_0e5bda: mov r12,#0x1
0e5bdc  calls 0x0a70fc
0e5be0  jmpa cc_UC,0x0e5d4e
0e5be4  LAB_0e5be4: subb 0xf574,0xff1e
0e5be8  jmpa cc_UC,0x0e5d4e
0e5bec  LAB_0e5bec: mov r1,r8
0e5bee  add r1,#0x3
0e5bf0  movb RL4,[r1]
0e5bf2  movbz r4,RL4
0e5bf4  shr r4,#0x3
0e5bf6  movb RL5,[r4+#0xf575]
0e5bfa  movbz r4,RL5
0e5bfc  movb RL5,[r1]
0e5bfe  movbz r5,RL5
0e5c00  and r5,#0x7
0e5c02  mov r2,#0x1
0e5c04  shl r2,r5
0e5c06  and r4,r2
0e5c08  cmp r4,#0x0
0e5c0a  jmpa cc_EQ,0x0e5d4e
0e5c0e  calls 0x0a71a2
0e5c12  jmpa cc_UC,0x0e5d4e
0e5c16  LAB_0e5c16: subb 0xf574,0xff1e
0e5c1a  jmpa cc_UC,0x0e5d4e
0e5c1e  LAB_0e5c1e: movb RL4,[r8]
0e5c20  cmpb RL4,#0x19
0e5c24  jmpr cc_EQ,0x0e5c48
0e5c26  cmpb RL4,#0x16
0e5c2a  jmpr cc_EQ,0x0e5c50
0e5c2c  cmpb RL4,#0x17
0e5c30  jmpr cc_EQ,0x0e5c6e
0e5c32  cmpb RL4,#0x22
0e5c36  jmpr cc_EQ,0x0e5c9a
0e5c38  cmpb RL4,#0x30
0e5c3c  jmpr cc_EQ,0x0e5cec
0e5c3e  cmpb RL4,#0x2f
0e5c42  jmpr cc_EQ,0x0e5d18
0e5c44  jmpa cc_UC,0x0e5d44
0e5c48  LAB_0e5c48: mov 0xf9ce,0xff1c
0e5c4c  jmpa cc_UC,0x0e5d4e
0e5c50  LAB_0e5c50: movb RL4,[r8+#0x2]
0e5c54  cmpb RL4,#0x0
0e5c56  jmpr cc_EQ,0x0e5c5a
0e5c58  jmpr cc_UC,0x0e5c66
0e5c5a  LAB_0e5c5a: mov r4,#0x20
0e5c5e  mov 0xf9ce,r4
0e5c62  jmpa cc_UC,0x0e5d4e
0e5c66  LAB_0e5c66: subb 0xf574,0xff1e
0e5c6a  jmpa cc_UC,0x0e5d4e
0e5c6e  LAB_0e5c6e: mov r4,#0xf575
0e5c72  mov 0xf9d4,r4
0e5c76  mov r5,r8
0e5c78  add r5,#0x2
0e5c7a  mov 0xf9d6,r5
0e5c7e  mov r9,#0x0
0e5c80  LAB_0e5c80: mov r4,0xf9d6
0e5c84  sub 0xf9d6,0xff1e
0e5c88  mov r5,0xf9d4
0e5c8c  sub 0xf9d4,0xff1e
0e5c90  movb [r5],[r4]
0e5c92  add r9,#0x1
0e5c94  cmp r9,#0x1
0e5c96  jmpr cc_C,0x0e5c80
0e5c98  jmpr cc_UC,0x0e5d4e
0e5c9a  LAB_0e5c9a: movb RL4,[r8+#0x2]
0e5c9e  cmpb RL4,#0x3
0e5ca0  jmpr cc_EQ,0x0e5cb0
0e5ca2  cmpb RL4,#0x0
0e5ca4  jmpr cc_EQ,0x0e5cce
0e5ca6  cmpb RL4,#0x2
0e5ca8  jmpr cc_EQ,0x0e5cd6
0e5caa  cmpb RL4,#0x1
0e5cac  jmpr cc_EQ,0x0e5cde
0e5cae  jmpr cc_UC,0x0e5ce6
0e5cb0  LAB_0e5cb0: mov r12,#0x3
0e5cb2  calls 0x0a70fc
0e5cb6  movb RL4,#0x29
0e5cba  movb 0xf9d0,RL4
0e5cbe  mov r12,#0xf9d0
0e5cc2  calls 0x0e4e46
0e5cc6  mov r4,#0xa
0e5cc8  mov 0xf802,r4
0e5ccc  jmpr cc_UC,0x0e5d4e
0e5cce  LAB_0e5cce: mov r12,#0x0
0e5cd0  calls 0x0a70fc
0e5cd4  jmpr cc_UC,0x0e5d4e
0e5cd6  LAB_0e5cd6: mov r12,#0x2
0e5cd8  calls 0x0a70fc
0e5cdc  jmpr cc_UC,0x0e5d4e
0e5cde  LAB_0e5cde: mov r12,#0x1
0e5ce0  calls 0x0a70fc
0e5ce4  jmpr cc_UC,0x0e5d4e
0e5ce6  LAB_0e5ce6: subb 0xf574,0xff1e
0e5cea  jmpr cc_UC,0x0e5d4e
0e5cec  LAB_0e5cec: mov r1,r8
0e5cee  add r1,#0x3
0e5cf0  movb RL4,[r1]
0e5cf2  movbz r4,RL4
0e5cf4  shr r4,#0x3
0e5cf6  movb RL5,[r4+#0xf575]
0e5cfa  movbz r4,RL5
0e5cfc  movb RL5,[r1]
0e5cfe  movbz r5,RL5
0e5d00  and r5,#0x7
0e5d02  mov r2,#0x1
0e5d04  shl r2,r5
0e5d06  and r4,r2
0e5d08  cmp r4,#0x0
0e5d0a  jmpr cc_EQ,0x0e5d4e
0e5d0c  movb RL4,[r8+#0x2]
0e5d10  movbz r12,RL4
0e5d12  calls 0x0a6e1e
0e5d16  jmpr cc_UC,0x0e5d4e
0e5d18  LAB_0e5d18: mov r1,r8
0e5d1a  add r1,#0x3
0e5d1c  movb RL4,[r1]
0e5d1e  movbz r4,RL4
0e5d20  shr r4,#0x3
0e5d22  movb RL5,[r4+#0xf575]
0e5d26  movbz r4,RL5
0e5d28  movb RL5,[r1]
0e5d2a  movbz r5,RL5
0e5d2c  and r5,#0x7
0e5d2e  mov r2,#0x1
0e5d30  shl r2,r5
0e5d32  and r4,r2
0e5d34  cmp r4,#0x0
0e5d36  jmpr cc_EQ,0x0e5d4e
0e5d38  movb RL4,[r8+#0x2]
0e5d3c  movbz r12,RL4
0e5d3e  calls 0x0a6b04
0e5d42  jmpr cc_UC,0x0e5d4e
0e5d44  LAB_0e5d44: subb 0xf574,0xff1e
0e5d48  jmpr cc_UC,0x0e5d4e
0e5d4a  LAB_0e5d4a: subb 0xf574,0xff1e
0e5d4e  LAB_0e5d4e: movb RL4,RL6
0e5d50  mov r6,[r0+]
0e5d52  mov r8,[r0+]
0e5d54  mov r9,[r0+]
0e5d56  rets
*/
