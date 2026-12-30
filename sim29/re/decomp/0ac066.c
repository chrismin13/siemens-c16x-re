// cool_thst_diag_cb @ 0ac066  (302 bytes)

/* Output-driver diag table 0x91EDA[7]: map-controlled thermostat heater electrical diag (0xF858..60
   bit 6) -> DTC 0x5C (P0599/P0598/P0597, disabled in Focus, enabled in Caterham) */

ushort cool_thst_diag_cb(void)

{
  undefined2 uVar1;
  ushort uVar2;
  char cVar3;
  ushort uVar4;
  ushort uVar5;
  
  cool_thst_diag_inh_upd();
  uVar4 = DAT_00f860;
  if ((uVar4 & 0x40) == 0) {
    uVar4 = v_thst_fpump_flags;
    if ((((uVar4 & 0x80) == 0) && (uVar4 = DAT_00fdaa, (uVar4 & 0x1000) != 0)) &&
       (uVar4 = v_sens_pwr_flags, (uVar4 & 4) != 0)) {
      uVar4 = v_cool_thst_pwm_out;
      uVar5 = v_cool_thst_pwm_out;
      if (((DAT_0f19a8 == uVar5 || DAT_0f19a8 < uVar4) &&
          (uVar4 = v_cool_thst_pwm_out, uVar4 <= DAT_0f19a6)) ||
         (uVar4 = DAT_00f85e, (uVar4 & 0x40) != 0)) {
        uVar5 = 0x10;
        uVar4 = DAT_00f85e;
        if ((uVar4 & 0x40) != 0) {
          uVar4 = DAT_00f858;
          if ((uVar4 & 0x40) == 0) {
            uVar4 = DAT_00f85a;
            if ((uVar4 & 0x40) == 0) {
              uVar4 = DAT_00f85c;
              if ((uVar4 & 0x40) != 0) {
                uVar5 = 0x14;
                uVar4 = DAT_00f85c;
                DAT_00f85c = uVar4 & 0xffbf;
              }
            }
            else {
              uVar5 = 0x12;
              uVar4 = DAT_00f85a;
              DAT_00f85a = uVar4 & 0xffbf;
            }
          }
          else {
            uVar5 = 0x11;
            uVar4 = DAT_00f858;
            DAT_00f858 = uVar4 & 0xffbf;
          }
        }
        goto LAB_0ac118;
      }
    }
    uVar4 = DAT_00f858;
    DAT_00f858 = uVar4 & 0xffbf;
    uVar4 = DAT_00f85a;
    DAT_00f85a = uVar4 & 0xffbf;
    uVar4 = DAT_00f85c;
    DAT_00f85c = uVar4 & 0xffbf;
    uVar5 = 0;
  }
  else {
    uVar5 = 0;
  }
LAB_0ac118:
  *(ushort *)((uint3)((ushort)PTR_DAT_0926b4 & 0x3fff) + 0xf0000) =
       *(ushort *)((uint3)((ushort)PTR_DAT_0926b4 & 0x3fff) + 0xf0000) & 0xffef | (uVar5 >> 4) << 4;
  if (uVar5 >> 4 == 0) {
    uVar4 = *(ushort *)((uint3)((ushort)PTR_DAT_0926b4 & 0x3fff) + 0xf0000) >> 8 & 1;
  }
  else {
    if (((*(ushort *)((uint3)((ushort)PTR_DAT_0926b4 & 0x3fff) + 0xf0000) & 0x200) == 0) ||
       ((uVar5 & 0xf) != 0)) {
      obd_fault_report_deb(0x5c,uVar5,DAT_0f1721,DAT_0f1777,1);
      uVar4 = PSW;
      cVar3 = (char)((uVar4 & 0x40) >> 6);
    }
    else {
      cVar3 = '\0';
    }
    uVar4 = (ushort)cVar3;
  }
  uVar1 = PSW;
  uVar5 = PSW;
  uVar2 = PSW;
  PSW = uVar2 & 0xffbf | ((uVar5 & 8) >> 3 ^ 1) << 6;
  uVar1 = v_thst_fpump_flags;
  uVar2 = PSW;
  uVar5 = v_thst_fpump_flags;
  v_thst_fpump_flags = uVar5 & 0xfffe | (uVar2 & 0x40) >> 6;
  uVar1 = v_thst_fpump_flags;
  uVar5 = v_thst_fpump_flags;
  uVar2 = v_thst_fpump_flags;
  v_thst_fpump_flags = uVar2 & 0xfffd | (uVar5 & 1) << 1;
  return uVar4;
}


/* ---- disassembly ----
0ac066  mov [-r0],r9
0ac068  calls 0x0ac3ea
0ac06c  mov r4,0xf860
0ac070  and r4,#0x40
0ac074  cmp r4,#0x0
0ac076  jmpr cc_NE,0x0ac116
0ac078  jb 0xfd2e.0x7,0x0ac102
0ac07c  jnb 0xfdaa.0xc,0x0ac102
0ac080  jnb 0xfd86.0x2,0x0ac102
0ac084  mov r4,0x19a8
0ac088  cmp r4,0xca50
0ac08c  jmpr cc_UGT,0x0ac098
0ac08e  mov r5,0x19a6
0ac092  cmp r5,0xca50
0ac096  jmpr cc_NC,0x0ac0a4
0ac098  LAB_0ac098: mov r4,0xf85e
0ac09c  and r4,#0x40
0ac0a0  cmp r4,#0x0
0ac0a2  jmpr cc_EQ,0x0ac102
0ac0a4  LAB_0ac0a4: mov r9,#0x10
0ac0a8  mov r4,0xf85e
0ac0ac  and r4,#0x40
0ac0b0  cmp r4,#0x0
0ac0b2  jmpr cc_EQ,0x0ac118
0ac0b4  mov r4,0xf858
0ac0b8  and r4,#0x40
0ac0bc  cmp r4,#0x0
0ac0be  jmpr cc_EQ,0x0ac0ce
0ac0c0  mov r9,#0x11
0ac0c4  mov r4,#0xffbf
0ac0c8  and 0xf858,r4
0ac0cc  jmpr cc_UC,0x0ac118
0ac0ce  LAB_0ac0ce: mov r4,0xf85a
0ac0d2  and r4,#0x40
0ac0d6  cmp r4,#0x0
0ac0d8  jmpr cc_EQ,0x0ac0e8
0ac0da  mov r9,#0x12
0ac0de  mov r4,#0xffbf
0ac0e2  and 0xf85a,r4
0ac0e6  jmpr cc_UC,0x0ac118
0ac0e8  LAB_0ac0e8: mov r4,0xf85c
0ac0ec  and r4,#0x40
0ac0f0  cmp r4,#0x0
0ac0f2  jmpr cc_EQ,0x0ac118
0ac0f4  mov r9,#0x14
0ac0f8  mov r4,#0xffbf
0ac0fc  and 0xf85c,r4
0ac100  jmpr cc_UC,0x0ac118
0ac102  LAB_0ac102: mov r4,#0xffbf
0ac106  and 0xf858,r4
0ac10a  and 0xf85a,r4
0ac10e  and 0xf85c,r4
0ac112  mov r9,#0x0
0ac114  jmpr cc_UC,0x0ac118
0ac116  LAB_0ac116: mov r9,#0x0
0ac118  LAB_0ac118: mov r4,#0x10
0ac11c  and r4,r9
0ac11e  shr r4,#0x4
0ac120  mov r5,0x66b4
0ac124  and r4,#0x1
0ac126  shl r4,#0x4
0ac128  mov r2,[r5]
0ac12a  and r2,#0xffef
0ac12e  or r2,r4
0ac130  shr r4,#0x4
0ac132  mov [r5],r2
0ac134  cmp r4,#0x0
0ac136  jmpr cc_EQ,0x0ac176
0ac138  jmpr cc_UC,0x0ac13a
0ac13a  LAB_0ac13a: mov r4,0x66b4
0ac13e  mov r5,[r4]
0ac140  jnb r5.0x9,0x0ac154
0ac144  jmpr cc_UC,0x0ac146
0ac146  LAB_0ac146: mov r4,#0xf
0ac148  and r4,r9
0ac14a  cmp r4,#0x0
0ac14c  jmpr cc_NE,0x0ac154
0ac14e  jmpr cc_UC,0x0ac150
0ac150  LAB_0ac150: movb RL4,#0x0
0ac152  jmpr cc_UC,0x0ac172
0ac154  LAB_0ac154: mov r4,#0x1
0ac156  mov [-r0],r4
0ac158  mov r12,#0x5c
0ac15c  mov r13,r9
0ac15e  movbz r14,0x1721
0ac162  movbz r15,0x1777
0ac166  calls 0x0ae28c
0ac16a  add r0,#0x2
0ac16c  movb RL4,#0x0
0ac16e  bmov r4.0x0,0xff10.0x6
0ac172  LAB_0ac172: movbs r4,RL4
0ac174  jmpr cc_UC,0x0ac182
0ac176  LAB_0ac176: mov r4,0x66b4
0ac17a  mov r5,[r4]
0ac17c  shr r5,#0x8
0ac17e  and r5,#0x1
0ac180  mov r4,r5
0ac182  LAB_0ac182: cmp r4,#0x0
0ac184  bmovn 0xff10.0x6,0xff10.0x3
0ac188  bmov 0xfd2e.0x0,0xff10.0x6
0ac18c  bmov 0xfd2e.0x1,0xfd2e.0x0
0ac190  mov r9,[r0+]
0ac192  rets
*/
