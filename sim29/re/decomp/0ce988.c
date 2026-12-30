// lam_o2_down_resp_20ms @ 0ce988  (404 bytes)

/* WARNING: Removing unreachable block (ram,0x0ce9a6) */
/* WARNING: Removing unreachable block (ram,0x0cea70) */
/* WARNING: Removing unreachable block (ram,0x0cea96) */
/* Task 0x30 (10 ms, toggles 0xFD5E.8 -> 20 ms): checks ECT/VSS/cat-temp window, invokes 0ceb7a
   (DFCO fall -> DTC 0x76) and 0cedba (post-DFCO rise -> DTC 0x75) via 0ae4fc */

void lam_o2_down_resp_20ms(void)

{
  ushort uVar1;
  byte bVar2;
  ushort uVar3;
  ushort uVar4;
  undefined2 uVar5;
  short unaff_r8;
  undefined2 local_a;
  
  uVar1 = v_obd_lam_psp_flags;
  if ((uVar1 & 0x100) != 0) {
    uVar1 = v_obd_lam_psp_flags;
    if ((uVar1 & 0x20) == 0) {
      uVar1 = PSW;
      uVar3 = PSW;
      PSW = uVar3 & 0xffbf | ((uVar1 & 8) >> 3 ^ 1) << 6;
      uVar1 = PSW;
      uVar3 = PSW;
      uVar4 = PSW;
      PSW = uVar4 & 0xffbf | ((uVar3 & 8) >> 3 ^ 1) << 6;
      uVar3 = PSW;
      if (((((DAT_0f0fce & 0x80) == 0) && (bVar2 = v_ect, DAT_0f1f57 < bVar2)) &&
          ((DAT_0f0ede & 1) != 0)) &&
         (((bVar2 = v_vss_kmh, DAT_0f21f1 <= bVar2 && (bVar2 <= DAT_0f21e9)) &&
          (bVar2 = DAT_00d262._1_1_, DAT_0f1fc4 < bVar2)))) {
        DAT_0f0fce = DAT_0f0fce | 0x100;
        if ((uVar1 & 0x40) == 0) {
          uVar5 = lam_o2_down_dfco_fall_sm(0);
        }
        else {
          uVar5 = 0;
          PTR_DAT_0f0fd0._0_1_ = 1;
        }
        if ((uVar3 & 0x40) == 0) {
          local_a = lam_o2_down_dfco_rise_sm(0);
        }
        else {
          local_a = 0;
          PTR_DAT_0f0fe6._0_1_ = 1;
        }
      }
      else {
        DAT_0f0fce = DAT_0f0fce & 0xfeff;
        PTR_DAT_0f0fd0._0_1_ = 1;
        PTR_DAT_0f0fe6._0_1_ = 1;
        uVar5 = 0;
        local_a = 0;
      }
      obd_fault_report_imm(0x76,uVar5,1);
      uVar5 = v_obd_lam_psp_flags;
      uVar3 = PSW;
      uVar1 = v_obd_lam_psp_flags;
      v_obd_lam_psp_flags = uVar1 & 0xffbf | uVar3 & 0x40;
      obd_fault_report_imm(0x75,local_a,1);
      uVar3 = PSW;
      uVar1 = v_obd_lam_psp_flags;
      v_obd_lam_psp_flags = uVar1 & 0xff7f | ((uVar3 & 0x40) >> 6) << 7;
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
          v_obd_lam_psp_flags = uVar1 | 0x20;
          obd_fault_report_imm(0x76,0,1);
          uVar5 = v_obd_lam_psp_flags;
          uVar3 = PSW;
          uVar1 = v_obd_lam_psp_flags;
          v_obd_lam_psp_flags = uVar1 & 0xffbf | uVar3 & 0x40;
          obd_fault_report_imm(0x75,0,1);
          uVar5 = v_obd_lam_psp_flags;
          uVar3 = PSW;
          uVar1 = v_obd_lam_psp_flags;
          v_obd_lam_psp_flags = uVar1 & 0xff7f | ((uVar3 & 0x40) >> 6) << 7;
          uVar1 = v_obd_lam_psp_flags;
          v_obd_lam_psp_flags = uVar1 & 0xffef;
          goto LAB_0ceb0c;
        }
      }
      uVar1 = DAT_00cfce;
      if ((uVar1 & 0x100) == 0) {
        uVar1 = v_obd_lam_psp_flags;
        v_obd_lam_psp_flags = uVar1 & 0xffef;
      }
      else {
        uVar1 = v_obd_lam_psp_flags;
        v_obd_lam_psp_flags = uVar1 | 0x10;
      }
    }
    else {
      uVar1 = v_obd_lam_psp_flags;
      v_obd_lam_psp_flags = uVar1 & 0xffef;
      *(ushort *)((uint3)(unaff_r8 + 0x1a6U & 0x3fff) + 0xf0000) =
           *(ushort *)((uint3)(unaff_r8 + 0x1a6U & 0x3fff) + 0xf0000) & 0xfeff;
    }
  }
LAB_0ceb0c:
  uVar1 = v_obd_lam_psp_flags;
  uVar3 = v_obd_lam_psp_flags;
  v_obd_lam_psp_flags = uVar3 & 0xfeff | ((uVar1 & 0x100) >> 8 ^ 1) << 8;
  return;
}


/* ---- disassembly ----
0ce988  mov [-r0],r9
0ce98a  mov [-r0],r8
0ce98c  mov [-r0],r7
0ce98e  mov [-r0],r6
0ce990  sub r0,#0x2
0ce992  jb 0xfd5e.0x8,0x0ce99a
0ce996  jmpa cc_UC,0x0ceb0c
0ce99a  LAB_0ce99a: jnb 0xfd5e.0x5,0x0ce9a2
0ce99e  jmpa cc_UC,0x0ceafc
0ce9a2  LAB_0ce9a2: movb RL6,#0x0
0ce9a4  LAB_0ce9a4: cmpb RL6,#0x0
0ce9a6  jmpr cc_NE,0x0ce9d4
0ce9a8  mov r8,#0xce28
0ce9ac  mov r4,0x67b8
0ce9b0  mov r5,[r4]
0ce9b2  shr r5,#0x5
0ce9b4  and r5,#0x1
0ce9b6  cmp r5,#0x0
0ce9b8  bmovn 0xff10.0x6,0xff10.0x3
0ce9bc  bmov r9.0x0,0xff10.0x6
0ce9c0  mov r5,0x67ae
0ce9c4  mov r2,[r5]
0ce9c6  shr r2,#0x5
0ce9c8  and r2,#0x1
0ce9ca  cmp r2,#0x0
0ce9cc  bmovn 0xff10.0x6,0xff10.0x3
0ce9d0  bmov r9.0x1,0xff10.0x6
0ce9d4  LAB_0ce9d4: mov r4,r8
0ce9d6  add r4,#0x1a6
0ce9da  mov r5,[r4]
0ce9dc  and r5,#0x80
0ce9e0  cmp r5,#0x0
0ce9e2  jmpr cc_NE,0x0cea50
0ce9e4  movb RL4,0xe30e
0ce9e8  cmpb RL4,0x1f57
0ce9ec  jmpr cc_ULE,0x0cea50
0ce9ee  mov r4,[r8+#0xb6]
0ce9f2  and r4,#0x1
0ce9f4  cmp r4,#0x0
0ce9f6  jmpr cc_EQ,0x0cea50
0ce9f8  movb RL4,0xe39e
0ce9fc  cmpb RL4,0x21f1
0cea00  jmpr cc_C,0x0cea50
0cea02  cmpb RL4,0x21e9
0cea06  jmpr cc_UGT,0x0cea50
0cea08  movb RL5,0xd263
0cea0c  cmpb RL5,0x1fc4
0cea10  jmpr cc_ULE,0x0cea50
0cea12  mov r4,r8
0cea14  add r4,#0x1a6
0cea18  mov r5,[r4]
0cea1a  or r5,#0x100
0cea1e  mov [r4],r5
0cea20  jb r9.0x0,0x0cea2e
0cea24  movbz r12,RL6
0cea26  calla cc_UC,0x0ceb7a
0cea2a  mov r7,r4
0cea2c  jmpr cc_UC,0x0cea36
0cea2e  LAB_0cea2e: mov r7,#0x0
0cea30  movb RL4,#0x1
0cea32  movb [r8+#0x1a8],RL4
0cea36  LAB_0cea36: jb r9.0x1,0x0cea44
0cea3a  movbz r12,RL6
0cea3c  calla cc_UC,0x0cedba
0cea40  mov [r0],r4
0cea42  jmpr cc_UC,0x0cea6e
0cea44  LAB_0cea44: mov r4,#0x0
0cea46  mov [r0],r4
0cea48  movb RL4,#0x1
0cea4a  movb [r8+#0x1be],RL4
0cea4e  jmpr cc_UC,0x0cea6e
0cea50  LAB_0cea50: mov r4,r8
0cea52  add r4,#0x1a6
0cea56  mov r5,[r4]
0cea58  and r5,#0xfeff
0cea5c  mov [r4],r5
0cea5e  movb RL4,#0x1
0cea60  movb [r8+#0x1a8],RL4
0cea64  movb [r8+#0x1be],RL4
0cea68  mov r7,#0x0
0cea6a  mov r4,#0x0
0cea6c  mov [r0],r4
0cea6e  LAB_0cea6e: cmpb RL6,#0x0
0cea70  jmpr cc_NE,0x0cea92
0cea72  mov r12,#0x76
0cea76  mov r13,r7
0cea78  mov r14,#0x1
0cea7a  calls 0x0ae4fc
0cea7e  bmov 0xfd5e.0x6,0xff10.0x6
0cea82  mov r12,#0x75
0cea86  mov r13,[r0]
0cea88  mov r14,#0x1
0cea8a  calls 0x0ae4fc
0cea8e  bmov 0xfd5e.0x7,0xff10.0x6
0cea92  LAB_0cea92: addb RL6,#0x1
0cea94  cmpb RL6,#0x1
0cea96  jmpa cc_C,0x0ce9a4
0cea9a  mov r4,0x67b8
0cea9e  mov r5,[r4]
0ceaa0  shr r5,#0x5
0ceaa2  and r5,#0x1
0ceaa4  cmp r5,#0x0
0ceaa6  bmovn 0xff10.0x6,0xff10.0x3
0ceaaa  jnb 0xff10.0x6,0x0ceae8
0ceaae  mov r5,0x67ae
0ceab2  mov r2,[r5]
0ceab4  shr r2,#0x5
0ceab6  and r2,#0x1
0ceab8  cmp r2,#0x0
0ceaba  bmovn 0xff10.0x6,0xff10.0x3
0ceabe  jnb 0xff10.0x6,0x0ceae8
0ceac2  bset 0xfd5e.0x5
0ceac4  mov r12,#0x76
0ceac8  mov r13,#0x0
0ceaca  mov r14,#0x1
0ceacc  calls 0x0ae4fc
0cead0  bmov 0xfd5e.0x6,0xff10.0x6
0cead4  mov r12,#0x75
0cead8  mov r13,#0x0
0ceada  mov r14,#0x1
0ceadc  calls 0x0ae4fc
0ceae0  bmov 0xfd5e.0x7,0xff10.0x6
0ceae4  bclr 0xfd5e.0x4
0ceae6  jmpr cc_UC,0x0ceb0c
0ceae8  LAB_0ceae8: mov r4,0xcfce
0ceaec  and r4,#0x100
0ceaf0  cmp r4,#0x0
0ceaf2  jmpr cc_EQ,0x0ceaf8
0ceaf4  bset 0xfd5e.0x4
0ceaf6  jmpr cc_UC,0x0ceb0c
0ceaf8  LAB_0ceaf8: bclr 0xfd5e.0x4
0ceafa  jmpr cc_UC,0x0ceb0c
0ceafc  LAB_0ceafc: bclr 0xfd5e.0x4
0ceafe  mov r4,r8
0ceb00  add r4,#0x1a6
0ceb04  mov r5,[r4]
0ceb06  and r5,#0xfeff
0ceb0a  mov [r4],r5
0ceb0c  LAB_0ceb0c: bxor 0xfd5e.0x8,0xfd1e.0x0
0ceb10  add r0,#0x2
0ceb12  mov r6,[r0+]
0ceb14  mov r7,[r0+]
0ceb16  mov r8,[r0+]
0ceb18  mov r9,[r0+]
0ceb1a  rets
*/
