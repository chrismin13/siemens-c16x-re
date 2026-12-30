// can_nm_busoff_cb @ 0a70fc  (166 bytes)

/* CAN1 NM bus-off callback (from can_nm_sm 0e5ac2): reports bus-off DTC 0x0B (0xF1711/0xF1767),
   sets 0xFDF4.8, and resets all 3 RX node groups to safe defaults */

ushort can_nm_busoff_cb(ushort param_1)

{
  short sVar1;
  ushort uVar2;
  undefined2 uVar3;
  ushort uVar4;
  char cVar5;
  byte bVar6;
  
  if ((char)param_1 == '\x03') {
    uVar2 = v_can_cat_flags_fd24;
    if ((uVar2 & 0x40) == 0) {
      bVar6 = 0;
    }
    else {
      bVar6 = 0x11;
    }
    sVar1 = (short)(bVar6 & 0x10) >> 4;
    *(ushort *)((uint3)((ushort)PTR_DAT_09238a & 0x3fff) + 0xf0000) =
         *(ushort *)((uint3)((ushort)PTR_DAT_09238a & 0x3fff) + 0xf0000) & 0xffef | sVar1 << 4;
    if (sVar1 == 0) {
      param_1 = *(ushort *)((uint3)((ushort)PTR_DAT_09238a & 0x3fff) + 0xf0000) >> 8 & 1;
    }
    else {
      if (((*(ushort *)((uint3)((ushort)PTR_DAT_09238a & 0x3fff) + 0xf0000) & 0x200) == 0) ||
         ((bVar6 & 0xf) != 0)) {
        obd_fault_report_deb(0xb,bVar6,DAT_0f1711,DAT_0f1767,1,param_1);
        uVar2 = PSW;
        cVar5 = (char)((uVar2 & 0x40) >> 6);
      }
      else {
        cVar5 = '\0';
      }
      param_1 = (ushort)cVar5;
    }
    uVar3 = PSW;
    uVar2 = PSW;
    uVar4 = PSW;
    PSW = uVar4 & 0xffbf | ((uVar2 & 8) >> 3 ^ 1) << 6;
    uVar3 = v_sys_cfg_flags;
    uVar4 = PSW;
    uVar2 = v_sys_cfg_flags;
    v_sys_cfg_flags = uVar2 & 0xfeff | ((uVar4 & 0x40) >> 6) << 8;
    uVar2 = v_sys_cfg_flags;
    if ((uVar2 & 0x100) != 0) {
      can_diag_190_alive();
      can_diag_220_alive();
      can_diag_275_cruise_alive();
      param_1 = can_diag_275_cruise_plaus();
    }
  }
  return param_1;
}


/* ---- disassembly ----
0a70fc  mov [-r0],r12
0a70fe  mov [-r0],r6
0a7100  mov r4,r12
0a7102  cmpb RL4,#0x3
0a7104  jmpr cc_EQ,0x0a7108
0a7106  jmpr cc_UC,0x0a719c
0a7108  LAB_0a7108: jnb 0xfd24.0x6,0x0a7112
0a710c  movb RL6,#0x11
0a7110  jmpr cc_UC,0x0a7114
0a7112  LAB_0a7112: movb RL6,#0x0
0a7114  LAB_0a7114: movbz r4,RL6
0a7116  and r4,#0x10
0a711a  ashr r4,#0x4
0a711c  mov r5,0x638a
0a7120  and r4,#0x1
0a7122  shl r4,#0x4
0a7124  mov r2,[r5]
0a7126  and r2,#0xffef
0a712a  or r2,r4
0a712c  shr r4,#0x4
0a712e  mov [r5],r2
0a7130  cmp r4,#0x0
0a7132  jmpr cc_EQ,0x0a7172
0a7134  jmpr cc_UC,0x0a7136
0a7136  LAB_0a7136: mov r4,0x638a
0a713a  mov r5,[r4]
0a713c  jnb r5.0x9,0x0a7152
0a7140  jmpr cc_UC,0x0a7142
0a7142  LAB_0a7142: movbz r4,RL6
0a7144  and r4,#0xf
0a7148  cmp r4,#0x0
0a714a  jmpr cc_NE,0x0a7152
0a714c  jmpr cc_UC,0x0a714e
0a714e  LAB_0a714e: movb RL4,#0x0
0a7150  jmpr cc_UC,0x0a716e
0a7152  LAB_0a7152: mov r4,#0x1
0a7154  mov [-r0],r4
0a7156  mov r12,#0xb
0a7158  movbz r13,RL6
0a715a  movbz r14,0x1711
0a715e  movbz r15,0x1767
0a7162  calls 0x0ae28c
0a7166  add r0,#0x2
0a7168  movb RL4,#0x0
0a716a  bmov r4.0x0,0xff10.0x6
0a716e  LAB_0a716e: movbs r4,RL4
0a7170  jmpr cc_UC,0x0a717e
0a7172  LAB_0a7172: mov r4,0x638a
0a7176  mov r5,[r4]
0a7178  shr r5,#0x8
0a717a  and r5,#0x1
0a717c  mov r4,r5
0a717e  LAB_0a717e: cmp r4,#0x0
0a7180  bmovn 0xff10.0x6,0xff10.0x3
0a7184  bmov 0xfdf4.0x8,0xff10.0x6
0a7188  jnb 0xfdf4.0x8,0x0a719c
0a718c  calls 0x0a71a4
0a7190  calls 0x0a726e
0a7194  calls 0x0a73c2
0a7198  calls 0x0a756e
0a719c  LAB_0a719c: mov r6,[r0+]
0a719e  add r0,#0x2
0a71a0  rets
*/
