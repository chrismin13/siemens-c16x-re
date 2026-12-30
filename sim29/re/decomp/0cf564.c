// lam_o2_up_resp_10ms @ 0cf564  (512 bytes)

/* WARNING: Removing unreachable block (ram,0x0cf584) */
/* WARNING: Removing unreachable block (ram,0x0cf6b4) */
/* WARNING: Removing unreachable block (ram,0x0cf726) */
/* Task 0x0F (10 ms): coordinates upstream O2 slow-response (0cf7ae -> DTC 0x78) and
   switching-period (0cfba4 -> DTC 0x77) diagnostics via 0ae4fc */

void lam_o2_up_resp_10ms(void)

{
  ushort uVar1;
  undefined2 uVar2;
  ushort uVar3;
  ushort uVar4;
  ushort uVar5;
  short sVar6;
  ushort local_c;
  ushort local_a;
  
  uVar1 = DAT_00fdaa;
  if ((uVar1 & 0x1000) != 0) {
    uVar1 = v_obd_lam_psp_flags;
    if ((uVar1 & 0x400) == 0) {
      uVar1 = PSW;
      uVar3 = PSW;
      PSW = uVar3 & 0xffbf | ((uVar1 & 8) >> 3 ^ 1) << 6;
      uVar1 = PSW;
      uVar3 = PSW;
      uVar4 = PSW;
      PSW = uVar4 & 0xffbf | ((uVar3 & 8) >> 3 ^ 1) << 6;
      uVar3 = PSW;
      uVar4 = PSW;
      uVar5 = PSW;
      PSW = uVar5 & 0xffbf | ((uVar4 & 8) >> 3 ^ 1) << 6;
      uVar4 = PSW;
      sVar6 = (short)PTR_DAT_0f0fc0;
      if ((DAT_0f0eaa & 0x400) != 0) {
        if (DAT_0f0e86 < 0x2000) {
          if (DAT_0f0e86 < -0x2000) {
            sVar6 = -0x8000;
          }
          else {
            sVar6 = DAT_0f0e86 << 2;
          }
        }
        else {
          sVar6 = 0x7fff;
        }
        DAT_0f0fbe = sVar6;
        if (((DAT_0f0f9a & 2) != 0) && ((DAT_0f0e28 & 1) != 0)) {
          DAT_0f0fbe = (short)PTR_DAT_0f0fc0;
        }
      }
      PTR_DAT_0f0fc0._0_2_ = sVar6;
      if ((DAT_0f0e28 & 1) == 0) {
        DAT_0f0f9a = DAT_0f0f9a & 0xfffd;
      }
      else {
        DAT_0f0f9a = DAT_0f0f9a | 2;
      }
      if (((uVar4 & 0x40) == 0) && (((ushort)PTR_DAT_0f0f76 & 0x80) != 0)) {
        if (((uVar1 & 0x40) == 0) && ((DAT_0f0eaa & 0x2000) != 0)) {
          uVar1 = v_obd_lam_psp_flags;
          v_obd_lam_psp_flags = uVar1 | 0x200;
          local_c = lam_o2_up_slope_sm(0);
          local_c = local_c | 0x10;
        }
        else {
          local_c = 0;
        }
        if ((uVar3 & 0x40) == 0) {
          uVar1 = v_obd_lam_psp_flags;
          v_obd_lam_psp_flags = uVar1 | 0x200;
          local_a = lam_o2_up_period_sm(0);
          local_a = local_a | 0x10;
        }
        else {
          local_a = 0;
        }
      }
      else {
        local_c = 0;
        local_a = 0;
      }
      obd_fault_report_imm(0x78,local_c,1);
      uVar2 = v_obd_lam_psp_flags;
      uVar3 = PSW;
      uVar1 = v_obd_lam_psp_flags;
      v_obd_lam_psp_flags = uVar1 & 0xf7ff | ((uVar3 & 0x40) >> 6) << 0xb;
      obd_fault_report_imm(0x77,local_a,1);
      uVar3 = PSW;
      uVar1 = v_obd_lam_psp_flags;
      v_obd_lam_psp_flags = uVar1 & 0xefff | ((uVar3 & 0x40) >> 6) << 0xc;
      uVar1 = PSW;
      uVar3 = PSW;
      PSW = uVar3 & 0xffbf | ((uVar1 & 8) >> 3 ^ 1) << 6;
      uVar1 = PSW;
      if ((uVar1 & 0x40) != 0) {
        uVar1 = PSW;
        uVar3 = PSW;
        PSW = uVar3 & 0xffbf | ((uVar1 & 8) >> 3 ^ 1) << 6;
        uVar1 = PSW;
        if ((uVar1 & 0x40) != 0) {
          uVar1 = v_obd_lam_psp_flags;
          v_obd_lam_psp_flags = uVar1 | 0x400;
          obd_fault_report_imm(0x78,0,1);
          uVar2 = v_obd_lam_psp_flags;
          uVar3 = PSW;
          uVar1 = v_obd_lam_psp_flags;
          v_obd_lam_psp_flags = uVar1 & 0xf7ff | ((uVar3 & 0x40) >> 6) << 0xb;
          obd_fault_report_imm(0x77,0,1);
          uVar3 = PSW;
          uVar1 = v_obd_lam_psp_flags;
          v_obd_lam_psp_flags = uVar1 & 0xefff | ((uVar3 & 0x40) >> 6) << 0xc;
        }
      }
      uVar2 = PSW;
      uVar1 = PSW;
      uVar3 = PSW;
      PSW = uVar3 & 0xffbf | ((uVar1 & 8) >> 3 ^ 1) << 6;
      uVar1 = PSW;
      if ((uVar1 & 0x40) == 0) {
        uVar2 = PSW;
        uVar1 = PSW;
        uVar3 = PSW;
        PSW = uVar3 & 0xffbf | ((uVar1 & 8) >> 3 ^ 1) << 6;
        uVar1 = PSW;
        if ((uVar1 & 0x40) == 0) {
          uVar1 = v_obd_lam_psp_flags;
          v_obd_lam_psp_flags = uVar1 & 0xfdff;
        }
      }
    }
    else {
      uVar1 = v_obd_lam_psp_flags;
      v_obd_lam_psp_flags = uVar1 & 0xfdff;
    }
  }
  return;
}


/* ---- disassembly ----
0cf564  mov [-r0],r9
0cf566  mov [-r0],r8
0cf568  mov [-r0],r7
0cf56a  mov [-r0],r6
0cf56c  sub r0,#0x4
0cf56e  bclr r9.0x0
0cf570  jb 0xfdaa.0xc,0x0cf578
0cf574  jmpa cc_UC,0x0cf758
0cf578  LAB_0cf578: jnb 0xfd5e.0xa,0x0cf580
0cf57c  jmpa cc_UC,0x0cf756
0cf580  LAB_0cf580: movb RL6,#0x0
0cf582  LAB_0cf582: cmpb RL6,#0x0
0cf584  jmpr cc_NE,0x0cf5c4
0cf586  mov r8,#0xce28
0cf58a  mov r4,0x67cc
0cf58e  mov r5,[r4]
0cf590  shr r5,#0x5
0cf592  and r5,#0x1
0cf594  cmp r5,#0x0
0cf596  bmovn 0xff10.0x6,0xff10.0x3
0cf59a  bmov r9.0x1,0xff10.0x6
0cf59e  mov r5,0x67c2
0cf5a2  mov r2,[r5]
0cf5a4  shr r2,#0x5
0cf5a6  and r2,#0x1
0cf5a8  cmp r2,#0x0
0cf5aa  bmovn 0xff10.0x6,0xff10.0x3
0cf5ae  bmov r9.0x2,0xff10.0x6
0cf5b2  mov r2,0xcf9a
0cf5b6  and r2,#0x10
0cf5ba  cmp r2,#0x0
0cf5bc  bmovn 0xff10.0x6,0xff10.0x3
0cf5c0  bmov r9.0x0,0xff10.0x6
0cf5c4  LAB_0cf5c4: mov r1,r8
0cf5c6  add r1,#0x82
0cf5ca  mov r4,[r1]
0cf5cc  and r4,#0x400
0cf5d0  cmp r4,#0x0
0cf5d2  jmpr cc_EQ,0x0cf624
0cf5d4  mov r2,r8
0cf5d6  add r2,#0x5e
0cf5da  mov r4,[r2]
0cf5dc  cmp r4,#0x1fff
0cf5e0  jmpr cc_SLE,0x0cf5e8
0cf5e2  mov r7,#0x7fff
0cf5e6  jmpr cc_UC,0x0cf5fa
0cf5e8  LAB_0cf5e8: mov r4,[r2]
0cf5ea  cmp r4,#0xe000
0cf5ee  jmpr cc_SGE,0x0cf5f6
0cf5f0  mov r7,#0x8000
0cf5f4  jmpr cc_UC,0x0cf5fa
0cf5f6  LAB_0cf5f6: mov r7,[r2]
0cf5f8  shl r7,#0x2
0cf5fa  LAB_0cf5fa: mov r4,[r8+#0x172]
0cf5fe  and r4,#0x2
0cf600  cmp r4,#0x0
0cf602  jmpr cc_EQ,0x0cf60c
0cf604  mov r4,[r8]
0cf606  and r4,#0x1
0cf608  cmp r4,#0x0
0cf60a  jmpr cc_NE,0x0cf616
0cf60c  LAB_0cf60c: mov [r8+#0x196],r7
0cf610  mov [r8+#0x198],r7
0cf614  jmpr cc_UC,0x0cf624
0cf616  LAB_0cf616: mov r2,r8
0cf618  add r2,#0x198
0cf61c  mov r4,[r2]
0cf61e  mov [r8+#0x196],r4
0cf622  mov [r2],r7
0cf624  LAB_0cf624: mov r4,[r8]
0cf626  and r4,#0x1
0cf628  cmp r4,#0x0
0cf62a  jmpr cc_EQ,0x0cf63a
0cf62c  mov r4,r8
0cf62e  add r4,#0x172
0cf632  mov r5,[r4]
0cf634  or r5,#0x2
0cf636  mov [r4],r5
0cf638  jmpr cc_UC,0x0cf648
0cf63a  LAB_0cf63a: mov r4,r8
0cf63c  add r4,#0x172
0cf640  mov r5,[r4]
0cf642  and r5,#0xfffd
0cf646  mov [r4],r5
0cf648  LAB_0cf648: jb r9.0x0,0x0cf6a8
0cf64c  mov r4,[r8+#0x14e]
0cf650  and r4,#0x80
0cf654  cmp r4,#0x0
0cf656  jmpr cc_EQ,0x0cf6a8
0cf658  jb r9.0x1,0x0cf67c
0cf65c  mov r4,[r1]
0cf65e  and r4,#0x2000
0cf662  cmp r4,#0x0
0cf664  jmpr cc_EQ,0x0cf67c
0cf666  mov r4,#0x10
0cf66a  mov [r0],r4
0cf66c  bset 0xfd5e.0x9
0cf66e  movbz r12,RL6
0cf670  calla cc_UC,0x0cf7ae
0cf674  mov r5,[r0]
0cf676  or r5,r4
0cf678  mov [r0],r5
0cf67a  jmpr cc_UC,0x0cf680
0cf67c  LAB_0cf67c: mov r4,#0x0
0cf67e  mov [r0],r4
0cf680  LAB_0cf680: jb r9.0x2,0x0cf6a0
0cf684  mov r4,#0x10
0cf688  mov [r0+#0x2],r4
0cf68c  bset 0xfd5e.0x9
0cf68e  movbz r12,RL6
0cf690  calla cc_UC,0x0cfba4
0cf694  mov r5,[r0+#0x2]
0cf698  or r5,r4
0cf69a  mov [r0+#0x2],r5
0cf69e  jmpr cc_UC,0x0cf6b2
0cf6a0  LAB_0cf6a0: mov r4,#0x0
0cf6a2  mov [r0+#0x2],r4
0cf6a6  jmpr cc_UC,0x0cf6b2
0cf6a8  LAB_0cf6a8: mov r4,#0x0
0cf6aa  mov [r0],r4
0cf6ac  mov r5,#0x0
0cf6ae  mov [r0+#0x2],r5
0cf6b2  LAB_0cf6b2: cmpb RL6,#0x0
0cf6b4  jmpr cc_NE,0x0cf6d8
0cf6b6  mov r12,#0x78
0cf6ba  mov r13,[r0]
0cf6bc  mov r14,#0x1
0cf6be  calls 0x0ae4fc
0cf6c2  bmov 0xfd5e.0xb,0xff10.0x6
0cf6c6  mov r12,#0x77
0cf6ca  mov r13,[r0+#0x2]
0cf6ce  mov r14,#0x1
0cf6d0  calls 0x0ae4fc
0cf6d4  bmov 0xfd5e.0xc,0xff10.0x6
0cf6d8  LAB_0cf6d8: mov r4,0x67cc
0cf6dc  mov r5,[r4]
0cf6de  shr r5,#0x5
0cf6e0  and r5,#0x1
0cf6e2  cmp r5,#0x0
0cf6e4  bmovn 0xff10.0x6,0xff10.0x3
0cf6e8  jnb 0xff10.0x6,0x0cf722
0cf6ec  mov r5,0x67c2
0cf6f0  mov r2,[r5]
0cf6f2  shr r2,#0x5
0cf6f4  and r2,#0x1
0cf6f6  cmp r2,#0x0
0cf6f8  bmovn 0xff10.0x6,0xff10.0x3
0cf6fc  jnb 0xff10.0x6,0x0cf722
0cf700  bset 0xfd5e.0xa
0cf702  mov r12,#0x78
0cf706  mov r13,#0x0
0cf708  mov r14,#0x1
0cf70a  calls 0x0ae4fc
0cf70e  bmov 0xfd5e.0xb,0xff10.0x6
0cf712  mov r12,#0x77
0cf716  mov r13,#0x0
0cf718  mov r14,#0x1
0cf71a  calls 0x0ae4fc
0cf71e  bmov 0xfd5e.0xc,0xff10.0x6
0cf722  LAB_0cf722: addb RL6,#0x1
0cf724  cmpb RL6,#0x1
0cf726  jmpa cc_C,0x0cf582
0cf72a  mov r4,0x67cc
0cf72e  mov r5,[r4]
0cf730  shr r5,#0x4
0cf732  and r5,#0x1
0cf734  cmp r5,#0x0
0cf736  bmovn 0xff10.0x6,0xff10.0x3
0cf73a  jb 0xff10.0x6,0x0cf758
0cf73e  mov r5,0x67c2
0cf742  mov r2,[r5]
0cf744  shr r2,#0x4
0cf746  and r2,#0x1
0cf748  cmp r2,#0x0
0cf74a  bmovn 0xff10.0x6,0xff10.0x3
0cf74e  jb 0xff10.0x6,0x0cf758
0cf752  bclr 0xfd5e.0x9
0cf754  jmpr cc_UC,0x0cf758
0cf756  LAB_0cf756: bclr 0xfd5e.0x9
0cf758  LAB_0cf758: add r0,#0x4
0cf75a  mov r6,[r0+]
0cf75c  mov r7,[r0+]
0cf75e  mov r8,[r0+]
0cf760  mov r9,[r0+]
0cf762  rets
*/
