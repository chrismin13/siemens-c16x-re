// obd_ff_read_svc @ 0af610  (882 bytes)

/* Mode $02 / KWP freeze-frame reader (called by 0bd734 & 0a12a2): locates slot matching DTC or
   highest-priority OBD slot, decodes DTC & copies freeze frame via 0af232 */

undefined1
obd_ff_read_svc(char param_1,undefined1 param_2,undefined2 param_3,short param_4,byte unaff_00000000
               ,ushort unaff_00000002,ushort param_7)

{
  short sVar1;
  ushort uVar2;
  ushort uVar3;
  byte bVar4;
  undefined1 uVar5;
  char cVar6;
  undefined1 uVar7;
  byte bVar8;
  short sVar9;
  byte local_20;
  byte local_1f;
  ushort local_1c;
  byte local_1a;
  char local_15;
  char local_14;
  byte local_13;
  byte local_12;
  undefined1 local_2;
  
  local_13 = 0;
  local_12 = 0;
  uVar7 = 0;
  bVar8 = 0;
  *(undefined1 *)((uint3)(unaff_00000002 & 0x3fff) + 0xf0000) = 0;
  local_14 = '\0';
  local_15 = '\0';
  DAT_00f68e = 0;
  if ((((char)param_3 == '\0') && (param_1 == '\x02')) && (param_4 == 0)) {
    local_20 = 0xff;
    for (bVar8 = 0; bVar4 = v_obd_dtc_slot_cnt, bVar8 < bVar4; bVar8 = bVar8 + 1) {
      uVar2 = (ushort)bVar8 * 10 + 0xc3ec;
      bVar4 = local_20;
      if (((*(byte *)((uint3)(*(byte *)((uint3)(*(short *)((uint3)(ushort)(*(short *)((uint3)(uVar2 
                                                  & 0x3fff) + 0xf0000) * 10) + 0x9231a) + 0x10U &
                                               0x3fff) + 0xf0000) & 0xf) + 0xf0cbe) & 0x10) != 0) &&
         ((*(ushort *)((uint3)((ushort)bVar8 * 10 + 0xc3ee & 0x3fff) + 0xf0000) & 0x200) != 0)) {
        uVar2 = *(ushort *)
                 ((uint3)(ushort)(*(short *)((uint3)(uVar2 & 0x3fff) + 0xf0000) * 10) + 0x9231e) &
                0xf;
        bVar4 = bVar8;
        if ((uVar2 == 3) || (uVar2 == 2)) {
          bVar8 = v_obd_dtc_slot_cnt;
        }
        else if (local_20 != 0xff) {
          bVar4 = local_20;
        }
      }
      local_20 = bVar4;
    }
    if (local_20 == 0xff) {
      sVar9 = 0;
    }
    else {
      sVar9 = (ushort)local_20 * 10 + -0x3c16;
    }
    if (sVar9 != 0) {
      uVar7 = *(undefined1 *)((uint3)(sVar9 + 9U & 0x3fff) + 0xf0000);
      sVar1 = *(short *)((uint3)(sVar9 + 2U & 0x3fff) + 0xf0000);
      uVar3 = sVar1 * 10;
      uVar2 = *(ushort *)((uint3)uVar3 + 0x9231e) & 0xf;
      if (uVar2 == 3) {
        if (sVar1 == 0x79) {
          local_1c = v_obd_misf_cyl_conf;
        }
        else if (sVar1 == 0x7a) {
          local_1c = DAT_00c64c;
        }
        else {
          local_1c = DAT_00c64e;
        }
        if ((local_1c & 0x1000) == 0) {
          if ((local_1c & 0x2000) == 0) {
            local_1f = 0;
            do {
              if ((local_1c & 1 << (ushort)local_1f) != 0) {
                local_14 = local_14 + '\x01';
                local_12 = local_1f;
              }
              local_1f = local_1f + 1;
            } while (local_1f < 4);
            if (local_14 == '\x01') {
              DAT_00f68e = *(undefined2 *)((uint3)local_12 * 2 + 0xf0d0e);
            }
            else {
              DAT_00f68e = DAT_0f0d16;
            }
          }
          else {
            DAT_00f68e = DAT_0f0d16;
          }
        }
        else {
          DAT_00f68e = PTR_DAT_0f0d18._0_2_;
        }
      }
      else {
        local_1a = 0;
        do {
          if ((*(ushort *)((uint3)(sVar9 + 4U & 0x3fff) + 0xf0000) >> 0xc & 1 << (ushort)local_1a)
              != 0) {
            local_15 = local_15 + '\x01';
            local_13 = local_1a;
          }
          local_1a = local_1a + 1;
        } while (local_1a < 4);
        if (local_15 == '\x01') {
          DAT_00f68e = *(undefined2 *)
                        ((uint3)(*(short *)((uint3)uVar3 + 0x9231a) + (ushort)local_13 * 2 & 0x3fff)
                        + 0xf0000);
        }
        else {
          DAT_00f68e = *(undefined2 *)
                        ((uint3)(*(short *)((uint3)uVar3 + 0x9231a) + 8U & 0x3fff) + 0xf0000);
        }
      }
      if (*(byte *)((uint3)(unaff_00000002 & 0x3fff) + 0xf0000) + 1 < (ushort)unaff_00000000) {
        uVar5 = DAT_00f68e._1_1_;
        *(undefined1 *)((uint3)(param_7 & 0x3fff) + 0xf0000) = uVar5;
        uVar5 = DAT_00f68e._0_1_;
        *(undefined1 *)((uint3)(param_7 + 1 & 0x3fff) + 0xf0000) = uVar5;
        *(char *)((uint3)(unaff_00000002 & 0x3fff) + 0xf0000) =
             *(char *)((uint3)(unaff_00000002 & 0x3fff) + 0xf0000) + '\x02';
        uVar7 = obd_ff_copy_sections(2,uVar7,unaff_00000000,unaff_00000002,&param_7,uVar2,param_3);
      }
      else {
        uVar7 = 2;
      }
    }
  }
  else if (param_4 == 0) {
    uVar7 = 0;
  }
  else {
    while( true ) {
      uVar7 = 0;
      bVar4 = v_obd_dtc_slot_cnt;
      if (bVar4 <= bVar8) break;
      uVar7 = *(undefined1 *)((uint3)((ushort)bVar8 * 10 + 0xc3f3 & 0x3fff) + 0xf0000);
      cVar6 = obd_slot_emit_dtcs((ushort)bVar8 * 10 + -0x3c16,param_4,param_2,0);
      if (cVar6 == '\x01') {
        if ((ushort)unaff_00000000 <= *(byte *)((uint3)(unaff_00000002 & 0x3fff) + 0xf0000) + 1) {
          return 2;
        }
        *(char *)((uint3)(param_7 & 0x3fff) + 0xf0000) = (char)((ushort)param_4 >> 8);
        local_2 = (undefined1)param_4;
        *(undefined1 *)((uint3)(param_7 + 1 & 0x3fff) + 0xf0000) = local_2;
        *(char *)((uint3)(unaff_00000002 & 0x3fff) + 0xf0000) =
             *(char *)((uint3)(unaff_00000002 & 0x3fff) + 0xf0000) + '\x02';
        uVar7 = obd_ff_copy_sections(param_1,uVar7,unaff_00000000,unaff_00000002,&param_7,param_3);
        return uVar7;
      }
      bVar8 = bVar8 + 1;
    }
  }
  return uVar7;
}


/* ---- disassembly ----
0af610  mov [-r0],r15
0af612  mov [-r0],r14
0af614  mov [-r0],r13
0af616  mov [-r0],r12
0af618  mov [-r0],r9
0af61a  mov [-r0],r8
0af61c  mov [-r0],r7
0af61e  mov [-r0],r6
0af620  sub r0,#0x10
0af624  movb RL4,#0x0
0af626  movb [r0+#0xd],RL4
0af62a  movb RL5,#0x0
0af62c  movb [r0+#0xe],RL5
0af630  movb RL7,#0x0
0af632  movb RL6,#0x0
0af634  movb RL3,#0x0
0af636  mov r4,[r0+#0x22]
0af63a  movb [r4],RL3
0af63c  movb [r0+#0xc],RL3
0af640  movb RL4,#0x0
0af642  movb [r0+#0xb],RL4
0af646  mov 0xf68e,0xff1c
0af64a  mov r5,r14
0af64c  cmpb RL5,#0x0
0af64e  jmpa cc_NE,0x0af8b8
0af652  mov r5,r12
0af654  cmpb RL5,#0x2
0af656  jmpa cc_NE,0x0af8b8
0af65a  cmp r15,#0x0
0af65c  jmpa cc_NE,0x0af8b8
0af660  movb RL6,#0x0
0af662  movb RL5,#0xff
0af666  movb [r0],RL5
0af668  jmpr cc_UC,0x0af6de
0af66a  LAB_0af66a: mov r9,#0xc3ea
0af66e  movbz r4,RL6
0af670  mov r5,r4
0af672  shl r5,#0x2
0af674  add r5,r4
0af676  shl r5,#0x1
0af678  add r9,r5
0af67a  mov r1,r9
0af67c  add r1,#0x2
0af67e  mov r4,[r1]
0af680  mov r5,r4
0af682  shl r5,#0x2
0af684  add r5,r4
0af686  shl r5,#0x1
0af688  mov r4,[r5+#0x631a]
0af68c  movb RL5,[r4+#0x10]
0af690  movbz r4,RL5
0af692  and r4,#0xf
0af696  movb RL5,[r4+#0xcbe]
0af69a  movbz r4,RL5
0af69c  and r4,#0x10
0af6a0  cmp r4,#0x0
0af6a2  jmpr cc_EQ,0x0af6dc
0af6a4  mov r4,[r9+#0x4]
0af6a8  jnb r4.0x9,0x0af6dc
0af6ac  mov r4,[r1]
0af6ae  mov r5,r4
0af6b0  shl r5,#0x2
0af6b2  add r5,r4
0af6b4  shl r5,#0x1
0af6b6  mov r4,[r5+#0x631e]
0af6ba  and r4,#0xf
0af6be  mov [r0+#0x8],r4
0af6c2  cmp r4,#0x3
0af6c4  jmpr cc_EQ,0x0af6d6
0af6c6  cmp r4,#0x2
0af6c8  jmpr cc_EQ,0x0af6d6
0af6ca  movb RL4,[r0]
0af6cc  cmpb RL4,#0xff
0af6d0  jmpr cc_NE,0x0af6dc
0af6d2  movb [r0],RL6
0af6d4  jmpr cc_UC,0x0af6dc
0af6d6  LAB_0af6d6: movb [r0],RL6
0af6d8  movb RL6,0xc3d0
0af6dc  LAB_0af6dc: addb RL6,#0x1
0af6de  LAB_0af6de: cmpb RL6,0xc3d0
0af6e2  jmpr cc_C,0x0af66a
0af6e4  movb RL4,[r0]
0af6e6  cmpb RL4,#0xff
0af6ea  jmpr cc_EQ,0x0af6fe
0af6ec  mov r9,#0xc3ea
0af6f0  movbz r4,RL4
0af6f2  mov r5,r4
0af6f4  shl r5,#0x2
0af6f6  add r5,r4
0af6f8  shl r5,#0x1
0af6fa  add r9,r5
0af6fc  jmpr cc_UC,0x0af700
0af6fe  LAB_0af6fe: mov r9,#0x0
0af700  LAB_0af700: cmp r9,#0x0
0af702  jmpa cc_EQ,0x0af96e
0af706  movb RL4,[r9+#0x9]
0af70a  movb [r0+#0xa],RL4
0af70e  mov r8,[r9+#0x2]
0af712  mov r4,r9
0af714  add r4,#0x4
0af716  mov r5,[r4]
0af718  mov [r0+#0x2],r5
0af71c  mov r1,r8
0af71e  shl r1,#0x2
0af720  add r1,r8
0af722  shl r1,#0x1
0af724  mov r4,[r1+#0x631e]
0af728  and r4,#0xf
0af72c  mov [r0+#0x8],r4
0af730  cmp r4,#0x3
0af732  jmpr cc_EQ,0x0af79e
0af734  movb RL4,#0x0
0af736  movb [r0+#0x6],RL4
0af73a  LAB_0af73a: mov r4,[r0+#0x2]
0af73e  shr r4,#0xc
0af740  and r4,#0xf
0af744  movb RL5,[r0+#0x6]
0af748  movbz r5,RL5
0af74a  mov r2,#0x1
0af74c  shl r2,r5
0af74e  and r4,r2
0af750  cmp r4,#0x0
0af752  jmpr cc_EQ,0x0af766
0af754  movb RL4,[r0+#0xb]
0af758  addb RL4,#0x1
0af75a  movb [r0+#0xb],RL4
0af75e  movb RL5,[r0+#0x6]
0af762  movb [r0+#0xd],RL5
0af766  LAB_0af766: movb RL4,[r0+#0x6]
0af76a  addb RL4,#0x1
0af76c  movb [r0+#0x6],RL4
0af770  cmpb RL4,#0x4
0af772  jmpr cc_C,0x0af73a
0af774  movb RL5,[r0+#0xb]
0af778  cmpb RL5,#0x1
0af77a  jmpr cc_EQ,0x0af78a
0af77c  mov r4,[r1+#0x631a]
0af780  mov r5,[r4+#0x8]
0af784  mov 0xf68e,r5
0af788  jmpr cc_UC,0x0af84e
0af78a  LAB_0af78a: mov r4,[r1+#0x631a]
0af78e  movb RL5,[r0+#0xd]
0af792  movbz r5,RL5
0af794  shl r5,#0x1
0af796  add r4,r5
0af798  mov 0xf68e,[r4]
0af79c  jmpr cc_UC,0x0af84e
0af79e  LAB_0af79e: cmp r8,#0x79
0af7a2  jmpr cc_NE,0x0af7ae
0af7a4  mov r4,0xc64a
0af7a8  mov [r0+#0x4],r4
0af7ac  jmpr cc_UC,0x0af7c6
0af7ae  LAB_0af7ae: cmp r8,#0x7a
0af7b2  jmpr cc_NE,0x0af7be
0af7b4  mov r4,0xc64c
0af7b8  mov [r0+#0x4],r4
0af7bc  jmpr cc_UC,0x0af7c6
0af7be  LAB_0af7be: mov r4,0xc64e
0af7c2  mov [r0+#0x4],r4
0af7c6  LAB_0af7c6: mov r4,[r0+#0x4]
0af7ca  and r4,#0x1000
0af7ce  cmp r4,#0x0
0af7d0  jmpr cc_EQ,0x0af7dc
0af7d2  mov r4,0xd18
0af7d6  mov 0xf68e,r4
0af7da  jmpr cc_UC,0x0af84e
0af7dc  LAB_0af7dc: mov r4,[r0+#0x4]
0af7e0  and r4,#0x2000
0af7e4  cmp r4,#0x0
0af7e6  jmpr cc_EQ,0x0af7f2
0af7e8  mov r4,0xd16
0af7ec  mov 0xf68e,r4
0af7f0  jmpr cc_UC,0x0af84e
0af7f2  LAB_0af7f2: movb RL4,#0x0
0af7f4  movb [r0+#0x1],RL4
0af7f8  LAB_0af7f8: movb RL4,[r0+#0x1]
0af7fc  movbz r4,RL4
0af7fe  mov r5,#0x1
0af800  shl r5,r4
0af802  mov r4,[r0+#0x4]
0af806  and r4,r5
0af808  cmp r4,#0x0
0af80a  jmpr cc_EQ,0x0af81e
0af80c  movb RL4,[r0+#0xc]
0af810  addb RL4,#0x1
0af812  movb [r0+#0xc],RL4
0af816  movb RL5,[r0+#0x1]
0af81a  movb [r0+#0xe],RL5
0af81e  LAB_0af81e: movb RL4,[r0+#0x1]
0af822  addb RL4,#0x1
0af824  movb [r0+#0x1],RL4
0af828  cmpb RL4,#0x4
0af82a  jmpr cc_C,0x0af7f8
0af82c  movb RL5,[r0+#0xc]
0af830  cmpb RL5,#0x1
0af832  jmpr cc_EQ,0x0af83e
0af834  mov r4,0xd16
0af838  mov 0xf68e,r4
0af83c  jmpr cc_UC,0x0af84e
0af83e  LAB_0af83e: movb RL4,[r0+#0xe]
0af842  movbz r4,RL4
0af844  shl r4,#0x1
0af846  mov r5,[r4+#0xd0e]
0af84a  mov 0xf68e,r5
0af84e  LAB_0af84e: mov r4,[r0+#0x22]
0af852  movb RL5,[r4]
0af854  movbz r5,RL5
0af856  add r5,#0x1
0af858  movb RL4,[r0+#0x20]
0af85c  movbz r4,RL4
0af85e  cmp r5,r4
0af860  jmpr cc_SGE,0x0af8b4
0af862  mov r4,[r0+#0x24]
0af866  add r4,#0x1
0af868  mov [r0+#0x24],r4
0af86c  sub r4,#0x1
0af86e  movb [r4],0xf68f
0af872  mov r4,[r0+#0x24]
0af876  add r4,#0x1
0af878  mov [r0+#0x24],r4
0af87c  sub r4,#0x1
0af87e  movb [r4],0xf68e
0af882  mov r4,[r0+#0x22]
0af886  movb RL5,[r4]
0af888  addb RL5,#0x2
0af88a  movb [r4],RL5
0af88c  mov r4,#0x24
0af890  add r4,r0
0af892  mov [-r0],r4
0af894  movb RL4,[r0+#0x1a]
0af898  movbz r12,RL4
0af89a  movb RL4,[r0+#0xc]
0af89e  movbz r13,RL4
0af8a0  movb RL4,[r0+#0x22]
0af8a4  movbz r14,RL4
0af8a6  mov r15,[r0+#0x24]
0af8aa  calls 0x0af232
0af8ae  add r0,#0x2
0af8b0  movb RL7,RL4
0af8b2  jmpr cc_UC,0x0af96e
0af8b4  LAB_0af8b4: movb RL7,#0x2
0af8b6  jmpr cc_UC,0x0af96e
0af8b8  LAB_0af8b8: mov r4,[r0+#0x1e]
0af8bc  cmp r4,#0x0
0af8be  jmpr cc_NE,0x0af968
0af8c0  movb RL7,#0x0
0af8c2  jmpr cc_UC,0x0af96e
0af8c4  LAB_0af8c4: mov r9,#0xc3ea
0af8c8  movbz r4,RL6
0af8ca  mov r5,r4
0af8cc  shl r5,#0x2
0af8ce  add r5,r4
0af8d0  shl r5,#0x1
0af8d2  add r9,r5
0af8d4  movb RL4,[r9+#0x9]
0af8d8  movb [r0+#0xa],RL4
0af8dc  mov r12,r9
0af8de  mov r13,[r0+#0x1e]
0af8e2  movb RL5,[r0+#0x1a]
0af8e6  movbz r14,RL5
0af8e8  mov r15,#0x0
0af8ea  calls 0x0aec1e
0af8ee  movb RL7,RL4
0af8f0  cmpb RL7,#0x1
0af8f2  jmpr cc_NE,0x0af964
0af8f4  mov r4,[r0+#0x22]
0af8f8  movb RL5,[r4]
0af8fa  movbz r5,RL5
0af8fc  add r5,#0x1
0af8fe  movb RL4,[r0+#0x20]
0af902  movbz r4,RL4
0af904  cmp r5,r4
0af906  jmpr cc_SGE,0x0af960
0af908  mov r4,[r0+#0x1e]
0af90c  shr r4,#0x8
0af90e  mov r5,[r0+#0x24]
0af912  add r5,#0x1
0af914  mov [r0+#0x24],r5
0af918  sub r5,#0x1
0af91a  movb [r5],RL4
0af91c  movb RL4,[r0+#0x1e]
0af920  mov r5,[r0+#0x24]
0af924  add r5,#0x1
0af926  mov [r0+#0x24],r5
0af92a  sub r5,#0x1
0af92c  movb [r5],RL4
0af92e  mov r4,[r0+#0x22]
0af932  movb RL5,[r4]
0af934  addb RL5,#0x2
0af936  movb [r4],RL5
0af938  mov r4,#0x24
0af93c  add r4,r0
0af93e  mov [-r0],r4
0af940  movb RL4,[r0+#0x1a]
0af944  movbz r12,RL4
0af946  movb RL4,[r0+#0xc]
0af94a  movbz r13,RL4
0af94c  movb RL4,[r0+#0x22]
0af950  movbz r14,RL4
0af952  mov r15,[r0+#0x24]
0af956  calls 0x0af232
0af95a  add r0,#0x2
0af95c  movb RL7,RL4
0af95e  jmpr cc_UC,0x0af96e
0af960  LAB_0af960: movb RL7,#0x2
0af962  jmpr cc_UC,0x0af96e
0af964  LAB_0af964: movb RL7,#0x0
0af966  addb RL6,#0x1
0af968  LAB_0af968: cmpb RL6,0xc3d0
0af96c  jmpr cc_C,0x0af8c4
0af96e  LAB_0af96e: movb RL4,RL7
0af970  add r0,#0x10
0af974  mov r6,[r0+]
0af976  mov r7,[r0+]
0af978  mov r8,[r0+]
0af97a  mov r9,[r0+]
0af97c  add r0,#0x8
0af980  rets
*/
