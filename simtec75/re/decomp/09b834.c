// can2_drv_api @ 09b834  (528 bytes)

/* CAN2 message layer, state 0xFBE4: 0 off, 0x20 on; status per message 0xCC58 (1 received, 2 read,
   3 sent, 4 sending). Codes: 0x17 on, 0x18 off, 0x26 send through a queue, 0x27 send directly, 0x28
   read a received message (0xFBE6, 10 bytes each), 0x29 status, 0x0F frame received (callback),
   0x10 frame sent (callback). Message table 0x934C2, 12 bytes each. Wrong codes count 0xCC57
   (09b834) */

undefined1 can2_drv_api(ushort param_1)

{
  char cVar1;
  byte bVar2;
  short *psVar3;
  short sVar4;
  ushort uVar5;
  ushort uVar6;
  undefined1 uVar7;
  
  if (v_can2_drv_state == 0) {
    if (*(char *)((uint3)(param_1 & 0x3fff) + 0x70000) == '\x17') {
      v_can2_drv_state = 0x20;
      return 0;
    }
  }
  else if (v_can2_drv_state == 0x20) {
    cVar1 = *(char *)((uint3)(param_1 & 0x3fff) + 0x70000);
    if (cVar1 == '\x18') {
      can2_msgstate_clear();
      return 0;
    }
    if (cVar1 == '&') {
      DAT_00fbd2 = 0x13;
      DAT_00fbd4 = *(ushort *)
                    ((uint3)((ushort)*(byte *)((uint3)(param_1 + 2 & 0x3fff) + 0x70000) * 0xc) +
                    0x934cc);
      DAT_00fbd6 = *(undefined1 *)((uint3)(param_1 + 3 & 0x3fff) + 0x70000);
      psVar3 = (short *)(param_1 + 4);
      DAT_00fbd8 = *(undefined2 *)((uint3)((ushort)psVar3 & 0x3fff) + 0x70000);
      if (*(char *)((uint3)(*(short *)((uint3)((ushort)psVar3 & 0x3fff) + 0x70000) + 2U & 0x3fff) +
                   0x70000) == '\x01') {
        *(undefined2 *)
         ((uint3)(*(short *)((uint3)((ushort)psVar3 & 0x3fff) + 0x70000) + 0xcU & 0x3fff) + 0x70000)
             = *(undefined2 *)((uint3)(DAT_00fbd4 & 0x3fff) + 0x70000);
        *(undefined2 *)((uint3)(*psVar3 + 0xeU & 0x3fff) + 0x70000) =
             *(undefined2 *)((uint3)(DAT_00fbd4 + 2 & 0x3fff) + 0x70000);
      }
    }
    else {
      if (cVar1 != '\'') {
        if (cVar1 != '(') {
          if (cVar1 == ')') {
            *(undefined1 *)((uint3)(param_1 + 3 & 0x3fff) + 0x70000) =
                 (&DAT_00cc58)[*(byte *)((uint3)(param_1 + 2 & 0x3fff) + 0x70000)];
            return 0;
          }
          if (cVar1 == '\x10') {
            bVar2 = *(byte *)((uint3)(*(ushort *)
                                       ((uint3)(*(short *)((uint3)(param_1 + 2 & 0x3fff) + 0x70000)
                                                + 6U & 0x3fff) + 0x70000) & 0x3fff) + 0x70000);
            (&DAT_00cc58)[bVar2] = *(undefined1 *)((uint3)(param_1 + 4 & 0x3fff) + 0x70000);
            sVar4 = *(short *)((uint3)(*(short *)((uint3)(param_1 + 2 & 0x3fff) + 0x70000) + 6U &
                                      0x3fff) + 0x70000);
            if (*(short *)((uint3)(sVar4 + 4U & 0x3fff) + 0x70000) == 0 &&
                *(short *)((uint3)(sVar4 + 6U & 0x3fff) + 0x70000) == 0) {
              return 0;
            }
            DAT_00fbe0 = 0x15;
            DAT_00fbe2 = bVar2;
          }
          else {
            if (cVar1 != '\x0f') goto LAB_09ba3a;
            bVar2 = *(byte *)((uint3)(*(ushort *)
                                       ((uint3)(*(short *)((uint3)(param_1 + 2 & 0x3fff) + 0x70000)
                                                + 6U & 0x3fff) + 0x70000) & 0x3fff) + 0x70000);
            sVar4 = (ushort)bVar2 * 10;
            uVar5 = sVar4 - 0x41a;
            *(undefined1 *)((uint3)(uVar5 & 0x3fff) + 0x70000) =
                 *(undefined1 *)((uint3)(param_1 + 4 & 0x3fff) + 0x70000);
            can2_memcpy_thunk(sVar4 + -0x419,param_1 + 5,
                              *(undefined1 *)((uint3)(uVar5 & 0x3fff) + 0x70000));
            (&DAT_00cc58)[(ushort)bVar2] = 1;
            sVar4 = *(short *)((uint3)(*(short *)((uint3)(param_1 + 2 & 0x3fff) + 0x70000) + 6U &
                                      0x3fff) + 0x70000);
            if (*(short *)((uint3)(sVar4 + 4U & 0x3fff) + 0x70000) == 0 &&
                *(short *)((uint3)(sVar4 + 6U & 0x3fff) + 0x70000) == 0) {
              return 0;
            }
            DAT_00fbe0 = 0x14;
            DAT_00fbe2 = bVar2;
          }
          can2_mode_sm_b(0xfbe0);
          return 0;
        }
        uVar6 = (ushort)*(byte *)((uint3)(param_1 + 2 & 0x3fff) + 0x70000);
        uVar5 = (short)&m_map_adc_to_pres_data + uVar6;
        if (*(char *)((uint3)(uVar5 & 0x3fff) + 0x70000) != '\0') {
          *(undefined1 *)((uint3)(uVar5 & 0x3fff) + 0x70000) = 2;
          sVar4 = uVar6 * 10;
          uVar5 = sVar4 - 0x41a;
          *(undefined1 *)((uint3)(param_1 + 3 & 0x3fff) + 0x70000) =
               *(undefined1 *)((uint3)(uVar5 & 0x3fff) + 0x70000);
          can2_memcpy_thunk(param_1 + 4,sVar4 + -0x419,
                            *(undefined1 *)((uint3)(uVar5 & 0x3fff) + 0x70000));
          return 0;
        }
        goto LAB_09ba3a;
      }
      uVar5 = (ushort)*(byte *)((uint3)(param_1 + 2 & 0x3fff) + 0x70000);
      (&DAT_00cc58)[uVar5] = 4;
      DAT_00fbd2 = 0x12;
      DAT_00fbd4 = *(ushort *)((uint3)(uVar5 * 0xc) + 0x934cc);
      DAT_00fbd6 = *(undefined1 *)((uint3)(param_1 + 3 & 0x3fff) + 0x70000);
      can2_memcpy_thunk(0xfbd7,param_1 + 4,*(undefined1 *)((uint3)(param_1 + 3 & 0x3fff) + 0x70000))
      ;
    }
    uVar7 = can2_hw_request(0xfbd2);
    return uVar7;
  }
LAB_09ba3a:
  DAT_00cc57 = DAT_00cc57 + '\x01';
  return 0;
}


/* ---- disassembly ----
09b834  mov [-r0],r6
09b836  movb RL6,#0x0
09b838  mov r13,0xfbe4
09b83c  jmpr cc_EQ,0x09b848
09b83e  cmp r13,#0x20
09b842  jmpr cc_EQ,0x09b85e
09b844  jmpa cc_UC,0x09ba3a
09b848  LAB_09b848: movb RL1,[r12]
09b84a  cmpb RL1,#0x17
09b84e  jmpa cc_NE,0x09ba3a
09b852  mov r12,#0x20
09b856  mov 0xfbe4,r12
09b85a  jmpa cc_UC,0x09ba3e
09b85e  LAB_09b85e: movb RL1,[r12]
09b860  cmpb RL1,#0x18
09b864  jmpr cc_EQ,0x09b898
09b866  cmpb RL1,#0x26
09b86a  jmpr cc_EQ,0x09b8a0
09b86c  cmpb RL1,#0x27
09b870  jmpa cc_EQ,0x09b8f6
09b874  cmpb RL1,#0x28
09b878  jmpa cc_EQ,0x09b944
09b87c  cmpb RL1,#0x29
09b880  jmpa cc_EQ,0x09b986
09b884  cmpb RL1,#0x10
09b888  jmpa cc_EQ,0x09b998
09b88c  cmpb RL1,#0xf
09b890  jmpa cc_EQ,0x09b9ca
09b894  jmpa cc_UC,0x09ba3a
09b898  LAB_09b898: calls 0x09bf4e
09b89c  jmpa cc_UC,0x09ba3e
09b8a0  LAB_09b8a0: movb RL6,#0x13
09b8a4  movb 0xfbd2,RL6
09b8a8  movb RL1,[r12+#0x2]
09b8ac  movbz r13,RL1
09b8ae  mov r14,r13
09b8b0  shl r14,#0x2
09b8b2  sub r14,r13
09b8b4  shl r14,#0x2
09b8b6  mov r13,[r14+#0xb4cc]
09b8ba  mov 0xfbd4,r13
09b8be  movb RL1,[r12+#0x3]
09b8c2  movb 0xfbd6,RL1
09b8c6  mov r13,r12
09b8c8  add r13,#0x4
09b8ca  mov r12,[r13]
09b8cc  mov 0xfbd8,r12
09b8d0  mov r14,[r13]
09b8d2  movb RL2,[r14+#0x2]
09b8d6  cmpb RL2,#0x1
09b8d8  jmpr cc_NE,0x09b936
09b8da  mov r14,0xfbd4
09b8de  mov r15,[r14]
09b8e0  mov r2,[r13]
09b8e2  mov [r2+#0xc],r15
09b8e6  mov r6,0xfbd4
09b8ea  mov r12,[r6+#0x2]
09b8ee  mov r13,[r13]
09b8f0  mov [r13+#0xe],r12
09b8f4  jmpr cc_UC,0x09b936
09b8f6  LAB_09b8f6: movb RL6,[r12+#0x2]
09b8fa  movbz r13,RL6
09b8fc  movb RL6,#0x4
09b8fe  movb [r13+#0xcc58],RL6
09b902  movb RL1,#0x12
09b906  movb 0xfbd2,RL1
09b90a  mov r14,r13
09b90c  shl r14,#0x2
09b90e  sub r14,r13
09b910  shl r14,#0x2
09b912  mov r13,[r14+#0xb4cc]
09b916  mov 0xfbd4,r13
09b91a  mov r13,r12
09b91c  add r13,#0x3
09b91e  movb 0xfbd6,[r13]
09b922  mov r14,r12
09b924  mov r12,#0xfbd7
09b928  mov r15,r13
09b92a  mov r13,r14
09b92c  add r13,#0x4
09b92e  movb RL2,[r15]
09b930  movbz r14,RL2
09b932  calls 0x09bf64
09b936  LAB_09b936: mov r12,#0xfbd2
09b93a  calls 0x09ba44
09b93e  movb RL6,RL4
09b940  jmpa cc_UC,0x09ba3e
09b944  LAB_09b944: movb RL1,[r12+#0x2]
09b948  movbz r13,RL1
09b94a  mov r14,#0xcc58
09b94e  add r14,r13
09b950  movb RL1,[r14]
09b952  jmpa cc_EQ,0x09ba3a
09b956  movb RL1,#0x2
09b958  movb [r14],RL1
09b95a  mov r15,r13
09b95c  mov r13,#0xfbe6
09b960  mov r14,r15
09b962  shl r14,#0x2
09b964  add r14,r15
09b966  shl r14,#0x1
09b968  add r13,r14
09b96a  movb RL2,[r13]
09b96c  movb [r12+#0x3],RL2
09b970  add r12,#0x4
09b972  mov r15,r13
09b974  mov r13,#0xfbe7
09b978  add r13,r14
09b97a  movb RL2,[r15]
09b97c  movbz r14,RL2
09b97e  calls 0x09bf64
09b982  jmpa cc_UC,0x09ba3e
09b986  LAB_09b986: movb RL1,[r12+#0x2]
09b98a  movbz r13,RL1
09b98c  movb RL1,[r13+#0xcc58]
09b990  movb [r12+#0x3],RL1
09b994  jmpa cc_UC,0x09ba3e
09b998  LAB_09b998: mov r14,r12
09b99a  add r14,#0x2
09b99c  mov r15,[r14]
09b99e  mov r1,[r15+#0x6]
09b9a2  movb RL1,[r1]
09b9a4  movbz r13,RL1
09b9a6  movb RL1,[r12+#0x4]
09b9aa  movb [r13+#0xcc58],RL1
09b9ae  mov r12,[r14]
09b9b0  mov r14,[r12+#0x6]
09b9b4  add r14,#0x4
09b9b6  mov r12,[r14+]
09b9b8  mov r15,[r14]
09b9ba  or r12,r15
09b9bc  jmpa cc_EQ,0x09ba3e
09b9c0  movb RL1,#0x15
09b9c4  movb 0xfbe0,RL1
09b9c8  jmpr cc_UC,0x09ba2a
09b9ca  LAB_09b9ca: mov r15,r12
09b9cc  add r15,#0x2
09b9ce  mov r14,[r15]
09b9d0  mov r1,[r14+#0x6]
09b9d4  movb RL1,[r1]
09b9d6  movbz r13,RL1
09b9d8  movb RL2,[r12+#0x4]
09b9dc  mov r1,#0xfbe6
09b9e0  mov r14,r13
09b9e2  shl r14,#0x2
09b9e4  add r14,r13
09b9e6  shl r14,#0x1
09b9e8  add r1,r14
09b9ea  movb [r1],RL2
09b9ec  mov [-r0],r15
09b9ee  mov [-r0],r13
09b9f0  mov [-r0],r1
09b9f2  mov r2,r12
09b9f4  mov r12,#0xfbe7
09b9f8  add r12,r14
09b9fa  mov r13,r2
09b9fc  add r13,#0x5
09b9fe  mov r1,[r0+]
09ba00  movb RL1,[r1]
09ba02  movbz r14,RL1
09ba04  calls 0x09bf64
09ba08  mov r13,[r0+]
09ba0a  mov r15,[r0+]
09ba0c  movb RL1,#0x1
09ba0e  movb [r13+#0xcc58],RL1
09ba12  mov r12,[r15]
09ba14  mov r14,[r12+#0x6]
09ba18  add r14,#0x4
09ba1a  mov r12,[r14+]
09ba1c  caseD_8b: mov r15,[r14]
09ba1e  or r12,r15
09ba20  jmpr cc_EQ,0x09ba3e
09ba22  movb RL2,#0x14
09ba26  movb 0xfbe0,RL2
09ba2a  LAB_09ba2a: mov r1,r13
09ba2c  movb 0xfbe2,RL1
09ba30  mov r12,#0xfbe0
09ba34  calls 0x09c0c0
09ba38  jmpr cc_UC,0x09ba3e
09ba3a  LAB_09ba3a: subb 0xcc57,0xff1e
09ba3e  LAB_09ba3e: movb RL4,RL6
09ba40  mov r6,[r0+]
09ba42  rets
*/
