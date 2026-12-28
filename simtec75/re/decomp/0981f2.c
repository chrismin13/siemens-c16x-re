// can_api_request @ 0981f2  (852 bytes)

/* Front door of the CAN1 software; R12 = request block {code, status, message index, length, data}.
   State 0xF908: 0 off, 0x20 on. From above: 0x13 start (clears the message status 0xCD5F[21], loads
   the time limits, opens ISO-TP, enables event 13), 0x14 stop, 0x15 status, 0x16 read a received
   message (0xF88A, 10 bytes each), 0x17 nothing, 0x18 send one frame, 0x19 send an ISO-TP message.
   From below: 0x26 sent, 0x27 received (copied to 0xF88A, time limit reloaded, callback of the
   message run), 0x23/0x24/0x25 ISO-TP results, 0x31 time limit over. Message table 0x93274, 16
   bytes each: index, flags, period x 10 ms, length, receive callback, sent callback, descriptor.
   Wrong codes only count 0xCD76 (0981f2) */

undefined1 can_api_request(ushort param_1)

{
  char cVar1;
  byte bVar2;
  short sVar3;
  ushort uVar4;
  byte bVar5;
  undefined1 uVar6;
  
  uVar6 = 0;
  if (DAT_00f908 == 0) {
    if (*(char *)((uint3)(param_1 & 0x3fff) + 0x70000) == '\x13') {
      bVar5 = 0;
      do {
        (&DAT_00cd5f)[bVar5] = 0;
        bVar5 = bVar5 + 1;
      } while (bVar5 < 0x15);
      bVar5 = 0;
      do {
        (&DAT_00cd74)[(ushort)bVar5] = *(undefined1 *)((uint3)(ushort)bVar5 + 0x933f7);
        bVar5 = bVar5 + 1;
      } while (bVar5 < 2);
      DAT_00f8ee = 0x2b;
      uVar6 = can_isotp(0xf8ee);
      DAT_00f908 = 0x20;
      v_sched_evt_enable = v_sched_evt_enable | 0x2000;
      return uVar6;
    }
  }
  else if (DAT_00f908 == 0x20) {
    cVar1 = *(char *)((uint3)(param_1 & 0x3fff) + 0x70000);
    if (cVar1 == '\x14') {
      DAT_00f8ee = 0x2c;
      uVar6 = can_isotp(0xf8ee);
      DAT_00f908 = 0;
      return uVar6;
    }
    if (cVar1 == '\x18') {
      bVar5 = *(byte *)((uint3)(param_1 + 2 & 0x3fff) + 0x70000);
      uVar4 = (ushort)bVar5;
      if ((*(byte *)((uint3)uVar4 + 0x933e2) != 0xff) && ((&DAT_00cd5f)[uVar4] == '\x04')) {
        DAT_00f904 = 0x2f;
        DAT_00f906 = bVar5;
        DAT_00f907 = *(byte *)((uint3)uVar4 + 0x933e2);
        can_drv_ctrl_sm(0xf904);
      }
      (&DAT_00cd5f)[uVar4] = 4;
      DAT_00f8ee = 0x2e;
      DAT_00f8f0 = *(undefined2 *)((uint3)bVar5 * 0x10 + 0x93282);
      DAT_00f8f2 = *(undefined1 *)((uint3)(param_1 + 3 & 0x3fff) + 0x70000);
      can_memcpy_thunk(0xf8f3,param_1 + 4,*(undefined1 *)((uint3)(param_1 + 3 & 0x3fff) + 0x70000));
    }
    else {
      if (cVar1 != '\x19') {
        if (cVar1 != '\x16') {
          if (cVar1 == '\x17') {
            return 0;
          }
          if (cVar1 == '\x15') {
            *(undefined1 *)((uint3)(param_1 + 3 & 0x3fff) + 0x70000) =
                 (&DAT_00cd5f)[*(byte *)((uint3)(param_1 + 2 & 0x3fff) + 0x70000)];
            return 0;
          }
          if (cVar1 == '&') {
            bVar5 = *(byte *)((uint3)(*(ushort *)
                                       ((uint3)(*(short *)((uint3)(param_1 + 2 & 0x3fff) + 0x70000)
                                                + 4U & 0x3fff) + 0x70000) & 0x3fff) + 0x70000);
            bVar2 = *(byte *)((uint3)(ushort)bVar5 + 0x933e2);
            (&DAT_00cd5f)[(ushort)bVar5] = *(undefined1 *)((uint3)(param_1 + 4 & 0x3fff) + 0x70000);
            if (bVar2 != 0xff) {
              DAT_00f904 = 0x30;
              DAT_00f906 = bVar5;
              DAT_00f907 = bVar2;
              uVar6 = can_drv_ctrl_sm(0xf904);
            }
            sVar3 = *(short *)((uint3)(*(short *)((uint3)(param_1 + 2 & 0x3fff) + 0x70000) + 4U &
                                      0x3fff) + 0x70000);
            if (*(short *)((uint3)(sVar3 + 8U & 0x3fff) + 0x70000) == 0 &&
                *(short *)((uint3)(sVar3 + 10U & 0x3fff) + 0x70000) == 0) {
              return uVar6;
            }
            DAT_00f8fc = 0xf;
          }
          else if (cVar1 == '#') {
            bVar5 = *(byte *)((uint3)(*(ushort *)
                                       ((uint3)(*(short *)((uint3)(param_1 + 2 & 0x3fff) + 0x70000)
                                                + 4U & 0x3fff) + 0x70000) & 0x3fff) + 0x70000);
            DAT_00f8fc = 0x12;
          }
          else if (cVar1 == '\'') {
            bVar5 = *(byte *)((uint3)(*(ushort *)
                                       ((uint3)(*(short *)((uint3)(param_1 + 2 & 0x3fff) + 0x70000)
                                                + 4U & 0x3fff) + 0x70000) & 0x3fff) + 0x70000);
            uVar4 = (ushort)bVar5 * 10 - 0x776;
            *(undefined1 *)((uint3)(uVar4 & 0x3fff) + 0x70000) =
                 *(undefined1 *)((uint3)(param_1 + 4 & 0x3fff) + 0x70000);
            can_memcpy_thunk((ushort)bVar5 * 10 + -0x775,param_1 + 5,
                             *(undefined1 *)((uint3)(uVar4 & 0x3fff) + 0x70000));
            (&DAT_00cd5f)[(ushort)bVar5] = 1;
            bVar2 = *(byte *)((uint3)(ushort)bVar5 + 0x933e2);
            if (bVar2 != 0xff) {
              (&DAT_00cd74)[(ushort)bVar2] = *(undefined1 *)((uint3)(ushort)bVar2 + 0x933f7);
              DAT_00f904 = 0x30;
              DAT_00f906 = bVar5;
              DAT_00f907 = bVar2;
              uVar6 = can_drv_ctrl_sm(0xf904);
            }
            sVar3 = *(short *)((uint3)(*(short *)(param_1 + 2) + 4U & 0x3fff) + 0x70000);
            if (*(short *)((uint3)(sVar3 + 4U & 0x3fff) + 0x70000) == 0 &&
                *(short *)((uint3)(sVar3 + 6U & 0x3fff) + 0x70000) == 0) {
              return uVar6;
            }
            DAT_00f8fc = 0xe;
          }
          else if (cVar1 == '$') {
            bVar5 = *(byte *)((uint3)(*(ushort *)
                                       ((uint3)(*(short *)((uint3)(param_1 + 2 & 0x3fff) + 0x70000)
                                                + 4U & 0x3fff) + 0x70000) & 0x3fff) + 0x70000);
            DAT_00f8fc = 0x10;
          }
          else {
            if (cVar1 != '%') {
              if (cVar1 == '1') {
                DAT_00f907 = *(byte *)((uint3)(param_1 + 2 & 0x3fff) + 0x70000);
                uVar4 = (ushort)DAT_00f907;
                (&DAT_00cd74)[uVar4] = *(char *)((uint3)uVar4 + 0x933f7) + -1;
                DAT_00f904 = 0x2f;
                DAT_00f906 = *(undefined1 *)((uint3)uVar4 + 0x933f9);
                uVar6 = can_drv_ctrl_sm(0xf904);
                return uVar6;
              }
              goto LAB_098538;
            }
            uVar4 = *(short *)((uint3)(param_1 + 2 & 0x3fff) + 0x70000) + 4;
            bVar5 = *(byte *)((uint3)(*(ushort *)((uint3)(uVar4 & 0x3fff) + 0x70000) & 0x3fff) +
                             0x70000);
            sVar3 = *(short *)((uint3)(uVar4 & 0x3fff) + 0x70000);
            if (*(short *)((uint3)(sVar3 + 4U & 0x3fff) + 0x70000) == 0 &&
                *(short *)((uint3)(sVar3 + 6U & 0x3fff) + 0x70000) == 0) {
              return 0;
            }
            DAT_00f8fc = 0x11;
          }
          DAT_00f8fe = bVar5;
          uVar6 = switchD_0b41ba::can_api_request_cont(0xf8fc);
          return uVar6;
        }
        bVar5 = *(byte *)((uint3)(param_1 + 2 & 0x3fff) + 0x70000);
        uVar4 = bVar5 + 0xcd5f;
        if (*(char *)((uint3)(uVar4 & 0x3fff) + 0x70000) != '\0') {
          *(undefined1 *)((uint3)(uVar4 & 0x3fff) + 0x70000) = 2;
          sVar3 = (ushort)bVar5 * 10;
          uVar4 = sVar3 - 0x776;
          *(undefined1 *)((uint3)(param_1 + 3 & 0x3fff) + 0x70000) =
               *(undefined1 *)((uint3)(uVar4 & 0x3fff) + 0x70000);
          can_memcpy_thunk(param_1 + 4,sVar3 + -0x775,
                           *(undefined1 *)((uint3)(uVar4 & 0x3fff) + 0x70000));
          return 0;
        }
        goto LAB_098538;
      }
      DAT_00f8f0 = *(undefined2 *)
                    ((uint3)*(byte *)((uint3)(param_1 + 2 & 0x3fff) + 0x70000) * 0x10 + 0x93282);
      DAT_00f8f2 = *(undefined1 *)((uint3)(param_1 + 3 & 0x3fff) + 0x70000);
      DAT_00f8ee = 0x2d;
    }
    uVar6 = can_isotp(0xf8ee);
    return uVar6;
  }
LAB_098538:
  DAT_00cd76 = DAT_00cd76 + '\x01';
  return 0;
}


/* ---- disassembly ----
0981f2  mov [-r0],r8
0981f4  mov [-r0],r7
0981f6  mov [-r0],r6
0981f8  movb RL7,#0x0
0981fa  mov r13,0xf908
0981fe  jmpr cc_EQ,0x09820a
098200  cmp r13,#0x20
098204  jmpr cc_EQ,0x098258
098206  jmpa cc_UC,0x098538
09820a  LAB_09820a: movb RL6,[r12]
09820c  cmpb RL6,#0x13
098210  jmpa cc_NE,0x098538
098214  movb RL1,#0x0
098216  LAB_098216: movb RL6,#0x0
098218  movbz r8,RL1
09821a  movb [r8+#0xcd5f],RL6
09821e  addb RL1,#0x1
098220  cmpb RL1,#0x15
098224  jmpr cc_C,0x098216
098226  movb RL1,RL6
098228  LAB_098228: movbz r12,RL1
09822a  movb RL6,[r12+#0xb3f7]
09822e  movb [r12+#0xcd74],RL6
098232  addb RL1,#0x1
098234  cmpb RL1,#0x2
098236  jmpr cc_C,0x098228
098238  movb RL6,#0x2b
09823c  movb 0xf8ee,RL6
098240  mov r12,#0xf8ee
098244  calls 0x098546
098248  movb RL7,RL4
09824a  mov r8,#0x20
09824e  mov 0xf908,r8
098252  bset 0xfdf6.0xd
098254  jmpa cc_UC,0x09853c
098258  LAB_098258: movb RL6,[r12]
09825a  cmpb RL6,#0x14
09825e  jmpr cc_EQ,0x0982ba
098260  cmpb RL6,#0x18
098264  jmpr cc_EQ,0x0982d4
098266  cmpb RL6,#0x19
09826a  jmpa cc_EQ,0x098346
09826e  cmpb RL6,#0x16
098272  jmpa cc_EQ,0x098374
098276  cmpb RL6,#0x17
09827a  jmpa cc_EQ,0x09853c
09827e  cmpb RL6,#0x15
098282  jmpa cc_EQ,0x0983b6
098286  cmpb RL6,#0x26
09828a  jmpa cc_EQ,0x0983c8
09828e  cmpb RL6,#0x23
098292  jmpa cc_EQ,0x098426
098296  cmpb RL6,#0x27
09829a  jmpa cc_EQ,0x09843c
09829e  cmpb RL6,#0x24
0982a2  jmpa cc_EQ,0x0984c6
0982a6  cmpb RL6,#0x25
0982aa  jmpa cc_EQ,0x0984da
0982ae  cmpb RL6,#0x31
0982b2  jmpa cc_EQ,0x098508
0982b6  jmpa cc_UC,0x098538
0982ba  LAB_0982ba: movb RL6,#0x2c
0982be  movb 0xf8ee,RL6
0982c2  mov r12,#0xf8ee
0982c6  calls 0x098546
0982ca  movb RL7,RL4
0982cc  mov 0xf908,0xff1c
0982d0  jmpa cc_UC,0x09853c
0982d4  LAB_0982d4: movb RL6,[r12+#0x2]
0982d8  movbz r13,RL6
0982da  movb RL1,[r13+#0xb3e2]
0982de  movbz r8,RL1
0982e0  cmp r8,#0xff
0982e4  jmpr cc_EQ,0x09830e
0982e6  movb RL7,[r13+#0xcd5f]
0982ea  cmpb RL7,#0x4
0982ec  jmpr cc_NE,0x09830e
0982ee  movb RL7,#0x2f
0982f2  movb 0xf904,RL7
0982f6  movb 0xf906,RL6
0982fa  movb 0xf907,RL1
0982fe  mov r8,r12
098300  mov r7,r13
098302  mov r12,#0xf904
098306  calls 0x099822
09830a  mov r13,r7
09830c  mov r12,r8
09830e  LAB_09830e: movb RL7,#0x4
098310  movb [r13+#0xcd5f],RL7
098314  movb RL1,#0x2e
098318  movb 0xf8ee,RL1
09831c  movbz r8,RL6
09831e  shl r8,#0x4
098320  mov r6,[r8+#0xb282]
098324  mov 0xf8f0,r6
098328  mov r13,r12
09832a  add r13,#0x3
09832c  movb 0xf8f2,[r13]
098330  mov r8,r12
098332  mov r12,#0xf8f3
098336  mov r14,r13
098338  mov r13,r8
09833a  add r13,#0x4
09833c  movb RL2,[r14]
09833e  movbz r14,RL2
098340  calls 0x0997ca
098344  jmpr cc_UC,0x098366
098346  LAB_098346: movb RL6,[r12+#0x2]
09834a  movbz r8,RL6
09834c  shl r8,#0x4
09834e  mov r6,[r8+#0xb282]
098352  mov 0xf8f0,r6
098356  movb RL7,[r12+#0x3]
09835a  movb 0xf8f2,RL7
09835e  movb RL1,#0x2d
098362  movb 0xf8ee,RL1
098366  LAB_098366: mov r12,#0xf8ee
09836a  calls 0x098546
09836e  movb RL7,RL4
098370  jmpa cc_UC,0x09853c
098374  LAB_098374: movb RL6,[r12+#0x2]
098378  mov r13,#0xcd5f
09837c  movbz r8,RL6
09837e  add r13,r8
098380  movb RL1,[r13]
098382  jmpa cc_EQ,0x098538
098386  movb RL1,#0x2
098388  movb [r13],RL1
09838a  mov r14,#0xf88a
09838e  movbz r8,RL6
098390  mov r13,r8
098392  shl r13,#0x2
098394  add r13,r8
098396  shl r13,#0x1
098398  add r14,r13
09839a  movb RL6,[r14]
09839c  movb [r12+#0x3],RL6
0983a0  add r12,#0x4
0983a2  mov r8,r13
0983a4  mov r13,#0xf88b
0983a8  add r13,r8
0983aa  movb RL6,[r14]
0983ac  movbz r14,RL6
0983ae  calls 0x0997ca
0983b2  jmpa cc_UC,0x09853c
0983b6  LAB_0983b6: movb RL6,[r12+#0x2]
0983ba  movbz r8,RL6
0983bc  movb RL6,[r8+#0xcd5f]
0983c0  movb [r12+#0x3],RL6
0983c4  jmpa cc_UC,0x09853c
0983c8  LAB_0983c8: mov r13,r12
0983ca  add r13,#0x2
0983cc  mov r8,[r13]
0983ce  mov r14,[r8+#0x4]
0983d2  movb RL6,[r14]
0983d4  movbz r14,RL6
0983d6  movb RL1,[r14+#0xb3e2]
0983da  movb RL2,[r12+#0x4]
0983de  movb [r14+#0xcd5f],RL2
0983e2  movbz r8,RL1
0983e4  cmp r8,#0xff
0983e8  jmpr cc_EQ,0x098408
0983ea  movb RL7,#0x30
0983ee  movb 0xf904,RL7
0983f2  movb 0xf906,RL6
0983f6  movb 0xf907,RL1
0983fa  mov r8,r13
0983fc  mov r12,#0xf904
098400  calls 0x099822
098404  movb RL7,RL4
098406  mov r13,r8
098408  LAB_098408: mov r8,[r13]
09840a  mov r12,[r8+#0x4]
09840e  add r12,#0x8
098412  mov r8,[r12+]
098414  mov r13,[r12]
098416  or r8,r13
098418  jmpa cc_EQ,0x09853c
09841c  movb RL7,#0xf
09841e  movb 0xf8fc,RL7
098422  jmpa cc_UC,0x0984f8
098426  LAB_098426: mov r8,[r12+#0x2]
09842a  mov r7,[r8+#0x4]
09842e  movb RL6,[r7]
098430  movb RL7,#0x12
098434  movb 0xf8fc,RL7
098438  jmpa cc_UC,0x0984f8
09843c  LAB_09843c: mov r8,r12
09843e  add r8,#0x2
098440  mov r13,[r8]
098442  mov r14,[r13+#0x4]
098446  movb RL6,[r14]
098448  movb RL1,[r12+#0x4]
09844c  mov r13,#0xf88a
098450  movbz r14,RL6
098452  mov r15,r14
098454  shl r14,#0x2
098456  add r14,r15
098458  shl r14,#0x1
09845a  add r13,r14
09845c  movb [r13],RL1
09845e  mov r15,r12
098460  mov r12,#0xf88b
098464  add r12,r14
098466  mov r14,r13
098468  mov r13,r15
09846a  add r13,#0x5
09846c  movb RL1,[r14]
09846e  movbz r14,RL1
098470  calls 0x0997ca
098474  movb RL1,#0x1
098476  movbz r12,RL6
098478  movb [r12+#0xcd5f],RL1
09847c  movb RL1,[r12+#0xb3e2]
098480  movbz r12,RL1
098482  cmp r12,#0xff
098486  jmpr cc_EQ,0x0984ac
098488  movbz r12,RL1
09848a  movb RL7,[r12+#0xb3f7]
09848e  movb [r12+#0xcd74],RL7
098492  movb RL7,#0x30
098496  movb 0xf904,RL7
09849a  movb 0xf906,RL6
09849e  movb 0xf907,RL1
0984a2  mov r12,#0xf904
0984a6  calls 0x099822
0984aa  movb RL7,RL4
0984ac  LAB_0984ac: mov r8,[r8]
0984ae  mov r12,[r8+#0x4]
0984b2  add r12,#0x4
0984b4  mov r8,[r12+]
0984b6  mov r13,[r12]
0984b8  or r8,r13
0984ba  jmpa cc_EQ,0x09853c
0984be  movb RL7,#0xe
0984c0  movb 0xf8fc,RL7
0984c4  jmpr cc_UC,0x0984f8
0984c6  LAB_0984c6: mov r8,[r12+#0x2]
0984ca  mov r7,[r8+#0x4]
0984ce  movb RL6,[r7]
0984d0  movb RL7,#0x10
0984d4  movb 0xf8fc,RL7
0984d8  jmpr cc_UC,0x0984f8
0984da  LAB_0984da: mov r13,[r12+#0x2]
0984de  add r13,#0x4
0984e0  mov r8,[r13]
0984e2  movb RL6,[r8]
0984e4  mov r8,[r13]
0984e6  add r8,#0x4
0984e8  mov r12,[r8+]
0984ea  mov r13,[r8]
0984ec  or r12,r13
0984ee  jmpr cc_EQ,0x09853c
0984f0  movb RL7,#0x11
0984f4  movb 0xf8fc,RL7
0984f8  LAB_0984f8: movb 0xf8fe,RL6
0984fc  mov r12,#0xf8fc
098500  calls 0x0b0000
098504  movb RL7,RL4
098506  jmpr cc_UC,0x09853c
098508  LAB_098508: movb RL1,[r12+#0x2]
09850c  movbz r12,RL1
09850e  movb RL6,[r12+#0xb3f7]
098512  subb RL6,#0x1
098514  movb [r12+#0xcd74],RL6
098518  movb RL6,#0x2f
09851c  movb 0xf904,RL6
098520  movb RL7,[r12+#0xb3f9]
098524  movb 0xf906,RL7
098528  movb 0xf907,RL1
09852c  mov r12,#0xf904
098530  calls 0x099822
098534  movb RL7,RL4
098536  jmpr cc_UC,0x09853c
098538  LAB_098538: subb 0xcd76,0xff1e
09853c  LAB_09853c: movb RL4,RL7
09853e  mov r6,[r0+]
098540  mov r7,[r0+]
098542  mov r8,[r0+]
098544  rets
*/
