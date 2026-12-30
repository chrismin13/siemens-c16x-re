// lam_postcat_diag_1s @ 0ce662  (308 bytes)

/* Task 0x43 (1 s Q3): monitors post-cat trim integrator 0xCE96 vs upper/lower limits 0xF1E7A/7C
   over window 0xF1EF0, reports DTC 0x74 via 0ae4fc -> 0xFD5C.15 */

void lam_postcat_diag_1s(void)

{
  ushort uVar1;
  short sVar2;
  undefined2 uVar3;
  ushort uVar4;
  ushort uVar5;
  
  uVar5 = 0;
  uVar1 = v_obd_lam_psp_flags;
  if ((((uVar1 & 1) == 0) && (uVar1 = v_fan_evap_flags_fd28, (uVar1 & 0x8000) == 0)) &&
     (uVar1 = DAT_00ce84, (uVar1 & 1) != 0)) {
    uVar5 = 0x10;
    uVar1 = DAT_00d1ec;
    if (uVar1 < DAT_0f1ef0) {
      uVar1 = PSW;
      uVar4 = PSW;
      PSW = uVar4 & 0xffbf | ((uVar1 & 8) >> 3 ^ 1) << 6;
      uVar1 = PSW;
      if ((uVar1 & 0x40) == 0) {
        uVar1 = DAT_00d1e6;
        if (uVar1 <= DAT_0f1e54) {
          DAT_00d1e6 = uVar1 + 1;
        }
        uVar1 = DAT_00d1e6;
        if (uVar1 == DAT_0f1e54) {
          uVar5 = 0x30;
        }
      }
      sVar2 = DAT_00ce96;
      if (DAT_0f1e7a < sVar2) {
        sVar2 = DAT_00d1e8;
        if (sVar2 != -1) {
          DAT_00d1e8 = sVar2 + 1;
        }
        uVar5 = uVar5 | 1;
      }
      else {
        sVar2 = DAT_00ce96;
        if (sVar2 < DAT_0f1e7c) {
          sVar2 = DAT_00d1ea;
          if (sVar2 != -1) {
            DAT_00d1ea = sVar2 + 1;
          }
          uVar5 = uVar5 | 2;
        }
      }
      sVar2 = DAT_00d1ec;
      if (((sVar2 != 0) ||
          ((*(ushort *)((uint3)((ushort)PTR_DAT_0927a4 & 0x3fff) + 0xf0000) & 0xf) != 0)) &&
         (sVar2 = DAT_00d1ec, sVar2 != -1)) {
        DAT_00d1ec = sVar2 + 1;
      }
      uVar1 = DAT_00d1e8;
      if (((DAT_0f1ee8 < uVar1) || (uVar1 = DAT_00d1ea, DAT_0f1eec < uVar1)) &&
         (DAT_0f1e7c < DAT_0f1e7a)) {
        uVar5 = uVar5 | 0x60;
        uVar1 = DAT_00ce84;
        if ((uVar1 & 0x20) == 0) {
          DAT_00e2d3 = 2;
        }
        else {
          DAT_00e2d3 = 1;
        }
      }
    }
    else {
      DAT_00d1ec = 0;
      DAT_00d1ea = 0;
      DAT_00d1e8 = 0;
      DAT_00e2d3 = 0;
    }
  }
  else {
    DAT_00d1ec = 0;
    DAT_00d1ea = 0;
    DAT_00d1e8 = 0;
    DAT_00e2d3 = 0;
  }
  obd_fault_report_imm(0x74,uVar5,1);
  uVar3 = v_mon_flags_fd5c;
  uVar1 = PSW;
  uVar5 = v_mon_flags_fd5c;
  v_mon_flags_fd5c = uVar5 & 0x7fff | ((uVar1 & 0x40) >> 6) << 0xf;
  return;
}


/* ---- disassembly ----
0ce662  mov [-r0],r9
0ce664  mov r9,#0x0
0ce666  jnb 0xfd5e.0x0,0x0ce66e
0ce66a  jmpa cc_UC,0x0ce772
0ce66e  LAB_0ce66e: jnb 0xfd28.0xf,0x0ce676
0ce672  jmpa cc_UC,0x0ce772
0ce676  LAB_0ce676: mov r4,0xce84
0ce67a  and r4,#0x1
0ce67c  cmp r4,#0x0
0ce67e  jmpa cc_EQ,0x0ce772
0ce682  mov r9,#0x10
0ce686  mov r4,0xd1ec
0ce68a  cmp r4,0x1ef0
0ce68e  jmpr cc_NC,0x0ce760
0ce690  mov r5,0x67a4
0ce694  mov r2,[r5]
0ce696  shr r2,#0x5
0ce698  and r2,#0x1
0ce69a  cmp r2,#0x0
0ce69c  bmovn 0xff10.0x6,0xff10.0x3
0ce6a0  jb 0xff10.0x6,0x0ce6c2
0ce6a4  mov r2,0xd1e6
0ce6a8  cmp r2,0x1e54
0ce6ac  jmpr cc_UGT,0x0ce6b4
0ce6ae  add r2,#0x1
0ce6b0  mov 0xd1e6,r2
0ce6b4  LAB_0ce6b4: mov r4,0xd1e6
0ce6b8  cmp r4,0x1e54
0ce6bc  jmpr cc_NE,0x0ce6c2
0ce6be  mov r9,#0x30
0ce6c2  LAB_0ce6c2: mov r4,0xce96
0ce6c6  cmp r4,0x1e7a
0ce6ca  jmpr cc_SLE,0x0ce6e0
0ce6cc  mov r5,0xd1e8
0ce6d0  cmp r5,#0xffff
0ce6d4  jmpr cc_NC,0x0ce6dc
0ce6d6  add r5,#0x1
0ce6d8  mov 0xd1e8,r5
0ce6dc  LAB_0ce6dc: or r9,#0x1
0ce6de  jmpr cc_UC,0x0ce6fc
0ce6e0  LAB_0ce6e0: mov r4,0xce96
0ce6e4  cmp r4,0x1e7c
0ce6e8  jmpr cc_SGE,0x0ce6fc
0ce6ea  mov r5,0xd1ea
0ce6ee  cmp r5,#0xffff
0ce6f2  jmpr cc_NC,0x0ce6fa
0ce6f4  add r5,#0x1
0ce6f6  mov 0xd1ea,r5
0ce6fa  LAB_0ce6fa: or r9,#0x2
0ce6fc  LAB_0ce6fc: mov r4,0xd1ec
0ce700  cmp r4,#0x0
0ce702  jmpr cc_UGT,0x0ce712
0ce704  mov r5,0x67a4
0ce708  mov r2,[r5]
0ce70a  and r2,#0xf
0ce70e  cmp r2,#0x0
0ce710  jmpr cc_EQ,0x0ce722
0ce712  LAB_0ce712: mov r4,0xd1ec
0ce716  cmp r4,#0xffff
0ce71a  jmpr cc_NC,0x0ce722
0ce71c  add r4,#0x1
0ce71e  mov 0xd1ec,r4
0ce722  LAB_0ce722: mov r4,0xd1e8
0ce726  cmp r4,0x1ee8
0ce72a  jmpr cc_UGT,0x0ce736
0ce72c  mov r5,0xd1ea
0ce730  cmp r5,0x1eec
0ce734  jmpr cc_ULE,0x0ce782
0ce736  LAB_0ce736: mov r4,0x1e7a
0ce73a  cmp r4,0x1e7c
0ce73e  jmpr cc_SLE,0x0ce782
0ce740  or r9,#0x60
0ce744  mov r5,0xce84
0ce748  and r5,#0x20
0ce74c  cmp r5,#0x0
0ce74e  jmpr cc_EQ,0x0ce758
0ce750  movb RL4,#0x1
0ce752  movb 0xe2d3,RL4
0ce756  jmpr cc_UC,0x0ce782
0ce758  LAB_0ce758: movb RL4,#0x2
0ce75a  movb 0xe2d3,RL4
0ce75e  jmpr cc_UC,0x0ce782
0ce760  LAB_0ce760: mov 0xd1ec,0xff1c
0ce764  mov 0xd1ea,0xff1c
0ce768  mov 0xd1e8,0xff1c
0ce76c  movb 0xe2d3,0xff1c
0ce770  jmpr cc_UC,0x0ce782
0ce772  LAB_0ce772: mov 0xd1ec,0xff1c
0ce776  mov 0xd1ea,0xff1c
0ce77a  mov 0xd1e8,0xff1c
0ce77e  movb 0xe2d3,0xff1c
0ce782  LAB_0ce782: mov r12,#0x74
0ce786  mov r13,r9
0ce788  mov r14,#0x1
0ce78a  calls 0x0ae4fc
0ce78e  bmov 0xfd5c.0xf,0xff10.0x6
0ce792  mov r9,[r0+]
0ce794  rets
*/
