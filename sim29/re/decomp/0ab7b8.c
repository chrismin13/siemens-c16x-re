// nvm_boot_load_diag @ 0ab7b8  (350 bytes)

/* WARNING: Removing unreachable block (ram,0x0ab858) */
/* WARNING: Removing unreachable block (ram,0x0ab7de) */
/* App boot init (0ddf18): runs nvm_eeprom_boot_load, checks 0xFDAA.9 & reports DTC 0x18 (P062F
   EEPROM) via 0ae28c, optionally triggers forced group 0/1 saves (0xF2279 / 'j') */

void nvm_boot_load_diag(void)

{
  ushort uVar1;
  undefined2 uVar2;
  ushort uVar3;
  
  nvm_eeprom_boot_load();
  uVar1 = DAT_00fdaa;
  if ((uVar1 & 0x200) == 0) {
    DAT_00f67e = 0;
    DAT_00f67e = 0x10;
    *(ushort *)((uint3)((ushort)PTR_DAT_09240c & 0x3fff) + 0xf0000) =
         *(ushort *)((uint3)((ushort)PTR_DAT_09240c & 0x3fff) + 0xf0000) & 0xffef | 0x10;
    if (((*(ushort *)((uint3)((ushort)PTR_DAT_09240c & 0x3fff) + 0xf0000) & 0x200) == 0) ||
       (uVar1 = DAT_00f67e, (uVar1 & 0xf) != 0)) {
      uVar2 = DAT_00f67e;
      obd_fault_report_deb(0x18,uVar2,DAT_0f171e,DAT_0f1774,1);
    }
    uVar1 = PSW;
    uVar3 = PSW;
    PSW = uVar3 & 0xffbf | ((uVar1 & 8) >> 3 ^ 1) << 6;
    uVar3 = PSW;
    uVar1 = v_sys_cfg_flags;
    v_sys_cfg_flags = uVar1 & 0x7fff | ((uVar3 & 0x40) >> 6) << 0xf;
  }
  else {
    DAT_00f67e = 1;
    DAT_00f67e = 0x11;
    *(ushort *)((uint3)((ushort)PTR_DAT_09240c & 0x3fff) + 0xf0000) =
         *(ushort *)((uint3)((ushort)PTR_DAT_09240c & 0x3fff) + 0xf0000) & 0xffef | 0x10;
    if (((*(ushort *)((uint3)((ushort)PTR_DAT_09240c & 0x3fff) + 0xf0000) & 0x200) == 0) ||
       (uVar1 = DAT_00f67e, (uVar1 & 0xf) != 0)) {
      uVar2 = DAT_00f67e;
      obd_fault_report_deb(0x18,uVar2,DAT_0f171e,DAT_0f1774,1);
    }
    uVar1 = PSW;
    uVar3 = PSW;
    PSW = uVar3 & 0xffbf | ((uVar1 & 8) >> 3 ^ 1) << 6;
    uVar3 = PSW;
    uVar1 = v_sys_cfg_flags;
    v_sys_cfg_flags = uVar1 & 0x7fff | ((uVar3 & 0x40) >> 6) << 0xf;
  }
  if (DAT_0f2279 == '\0') {
    uVar1 = v_ign_coil_fault_flags;
    v_ign_coil_fault_flags = uVar1 & 0xfffe;
  }
  if (*(char *)((uint3)DAT_000216 + (uint3)DAT_000218 * 0x10000) != 'j') {
    uVar1 = v_ign_coil_fault_flags;
    v_ign_coil_fault_flags = uVar1 & 0xfffd;
  }
  if ((DAT_0f2279 != '\0') && (uVar1 = v_ign_coil_fault_flags, (uVar1 & 1) == 0)) {
    nvm_eeprom_save_group(0);
    uVar1 = v_ign_coil_fault_flags;
    v_ign_coil_fault_flags = uVar1 | 1;
  }
  if ((*(char *)((uint3)DAT_000216 + (uint3)DAT_000218 * 0x10000) == 'j') &&
     (uVar1 = v_ign_coil_fault_flags, (uVar1 & 2) == 0)) {
    nvm_eeprom_save_group(1);
    uVar1 = v_ign_coil_fault_flags;
    v_ign_coil_fault_flags = uVar1 | 2;
  }
  return;
}


/* ---- disassembly ----
0ab7b8  calls 0x0e8afa
0ab7bc  jnb 0xfdaa.0x9,0x0ab83c
0ab7c0  mov r4,#0x1
0ab7c2  mov 0xf67e,r4
0ab7c6  mov r5,#0x11
0ab7ca  mov 0xf67e,r5
0ab7ce  mov r4,0x640c
0ab7d2  mov r2,[r4]
0ab7d4  bfldl r2,#0x10,#0x10
0ab7d8  mov [r4],r2
0ab7da  mov r4,#0x1
0ab7dc  cmp r4,#0x0
0ab7de  jmpr cc_EQ,0x0ab824
0ab7e0  jmpr cc_UC,0x0ab7e2
0ab7e2  LAB_0ab7e2: mov r4,0x640c
0ab7e6  mov r5,[r4]
0ab7e8  jnb r5.0x9,0x0ab800
0ab7ec  jmpr cc_UC,0x0ab7ee
0ab7ee  LAB_0ab7ee: mov r4,0xf67e
0ab7f2  and r4,#0xf
0ab7f6  cmp r4,#0x0
0ab7f8  jmpr cc_NE,0x0ab800
0ab7fa  jmpr cc_UC,0x0ab7fc
0ab7fc  LAB_0ab7fc: movb RL4,#0x0
0ab7fe  jmpr cc_UC,0x0ab820
0ab800  LAB_0ab800: mov r4,#0x1
0ab802  mov [-r0],r4
0ab804  mov r12,#0x18
0ab808  mov r13,0xf67e
0ab80c  movbz r14,0x171e
0ab810  movbz r15,0x1774
0ab814  calls 0x0ae28c
0ab818  add r0,#0x2
0ab81a  movb RL4,#0x0
0ab81c  bmov r4.0x0,0xff10.0x6
0ab820  LAB_0ab820: movbs r4,RL4
0ab822  jmpr cc_UC,0x0ab830
0ab824  LAB_0ab824: mov r4,0x640c
0ab828  mov r5,[r4]
0ab82a  shr r5,#0x8
0ab82c  and r5,#0x1
0ab82e  mov r4,r5
0ab830  LAB_0ab830: cmp r4,#0x0
0ab832  bmovn 0xff10.0x6,0xff10.0x3
0ab836  bmov 0xfdf4.0xf,0xff10.0x6
0ab83a  jmpr cc_UC,0x0ab8b4
0ab83c  LAB_0ab83c: mov 0xf67e,0xff1c
0ab840  mov r4,#0x10
0ab844  mov 0xf67e,r4
0ab848  mov r5,0x640c
0ab84c  mov r2,[r5]
0ab84e  bfldl r2,#0x10,#0x10
0ab852  mov [r5],r2
0ab854  mov r4,#0x1
0ab856  cmp r4,#0x0
0ab858  jmpr cc_EQ,0x0ab89e
0ab85a  jmpr cc_UC,0x0ab85c
0ab85c  LAB_0ab85c: mov r4,0x640c
0ab860  mov r5,[r4]
0ab862  jnb r5.0x9,0x0ab87a
0ab866  jmpr cc_UC,0x0ab868
0ab868  LAB_0ab868: mov r4,0xf67e
0ab86c  and r4,#0xf
0ab870  cmp r4,#0x0
0ab872  jmpr cc_NE,0x0ab87a
0ab874  jmpr cc_UC,0x0ab876
0ab876  LAB_0ab876: movb RL4,#0x0
0ab878  jmpr cc_UC,0x0ab89a
0ab87a  LAB_0ab87a: mov r4,#0x1
0ab87c  mov [-r0],r4
0ab87e  mov r12,#0x18
0ab882  mov r13,0xf67e
0ab886  movbz r14,0x171e
0ab88a  movbz r15,0x1774
0ab88e  calls 0x0ae28c
0ab892  add r0,#0x2
0ab894  movb RL4,#0x0
0ab896  bmov r4.0x0,0xff10.0x6
0ab89a  LAB_0ab89a: movbs r4,RL4
0ab89c  jmpr cc_UC,0x0ab8aa
0ab89e  LAB_0ab89e: mov r4,0x640c
0ab8a2  mov r5,[r4]
0ab8a4  shr r5,#0x8
0ab8a6  and r5,#0x1
0ab8a8  mov r4,r5
0ab8aa  LAB_0ab8aa: cmp r4,#0x0
0ab8ac  bmovn 0xff10.0x6,0xff10.0x3
0ab8b0  bmov 0xfdf4.0xf,0xff10.0x6
0ab8b4  LAB_0ab8b4: movb RL4,0x2279
0ab8b8  cmpb RL4,#0x0
0ab8ba  jmpr cc_NE,0x0ab8be
0ab8bc  bclr 0xfdf6.0x0
0ab8be  LAB_0ab8be: extp 0x0, #0x1
0ab8c2  mov r4,0x216
0ab8c6  extp 0x0, #0x1
0ab8ca  mov r5,0x218
0ab8ce  exts r5, #0x1
0ab8d0  movb RL3,[r4]
0ab8d2  cmpb RL3,#0x6a
0ab8d6  jmpr cc_EQ,0x0ab8da
0ab8d8  bclr 0xfdf6.0x1
0ab8da  LAB_0ab8da: movb RL4,0x2279
0ab8de  cmpb RL4,#0x0
0ab8e0  jmpr cc_EQ,0x0ab8ee
0ab8e2  jb 0xfdf6.0x0,0x0ab8ee
0ab8e6  mov r12,#0x0
0ab8e8  calls 0x0e968a
0ab8ec  bset 0xfdf6.0x0
0ab8ee  LAB_0ab8ee: extp 0x0, #0x1
0ab8f2  mov r4,0x216
0ab8f6  extp 0x0, #0x1
0ab8fa  mov r5,0x218
0ab8fe  exts r5, #0x1
0ab900  movb RL3,[r4]
0ab902  cmpb RL3,#0x6a
0ab906  jmpr cc_NE,0x0ab914
0ab908  jb 0xfdf6.0x1,0x0ab914
0ab90c  mov r12,#0x1
0ab90e  calls 0x0e968a
0ab912  bset 0xfdf6.0x1
0ab914  LAB_0ab914: rets
*/
