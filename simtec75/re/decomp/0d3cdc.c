// sys_trans_mode_from_config @ 0d3cdc  (500 bytes)

/* decodes DID 0x2E config word 0xE67E (0xC514 on this car) from NVM +0x9E/+0x9F into
   CBBA/CBBB/CBBC/CBB9 and FD74/FD76/FDC4.7, calls 0b2598/0aff44/0d3eea/0d3f38 */

void sys_trans_mode_from_config(void)

{
  char cVar1;
  ushort uVar2;
  ushort uVar3;
  
  DAT_00fd74 = DAT_00fd74 & 0xffbf;
  if ((v_nvm_flags & 0x10) == 0) {
    DAT_00cbbe = 0xff;
    DAT_00cbbd = 0xff;
  }
  else {
    uVar2 = v_nvm_blk_base;
    uVar3 = v_nvm_blk_base_hi;
    if ((v_nvm_flags & 0x40) != 0) {
      uVar2 = v_nvm_slot_ptr | v_nvm_slot_page << 0xe;
      uVar3 = v_nvm_slot_page >> 2;
    }
    DAT_00cbbd = *(byte *)((uint3)(uVar2 + 0x9e) + (uint3)(uVar3 + (0xff61 < uVar2)) * 0x10000);
    DAT_00cbbe = *(byte *)((uint3)(uVar2 + 0x9f) + (uint3)(uVar3 + (0xff60 < uVar2)) * 0x10000);
  }
  if ((DAT_00cbbd == 0xff) && (DAT_00cbbe == 0xff)) {
    v_config_word = 0;
  }
  else {
    DAT_00fd74 = DAT_00fd74 | 0x40;
    v_config_word = (ushort)DAT_00cbbd * 0x100 + (ushort)DAT_00cbbe;
  }
  if ((v_config_word & 0x10) == 0) {
    DAT_00fd74 = DAT_00fd74 & 0xfeff;
  }
  else {
    DAT_00fd74 = DAT_00fd74 | 0x100;
  }
  if ((v_config_word & 0x20) == 0) {
    DAT_00fd74 = DAT_00fd74 & 0xfdff;
  }
  else {
    DAT_00fd74 = DAT_00fd74 | 0x200;
  }
  if ((v_config_word & 0x2000) == 0) {
    DAT_00fd74 = DAT_00fd74 & 0x7fff;
  }
  else {
    DAT_00fd74 = DAT_00fd74 | 0x8000;
  }
  if ((v_config_word & 0x4000) == 0) {
    DAT_00fd74 = DAT_00fd74 & 0xbfff;
  }
  else {
    DAT_00fd74 = DAT_00fd74 | 0x4000;
  }
  if ((v_config_word & 0x8000) == 0) {
    DAT_00fd74 = DAT_00fd74 & 0xdfff;
  }
  else {
    DAT_00fd74 = DAT_00fd74 | 0x2000;
  }
  if (c_cfg_fd76_0_ovr_en == '\0') {
    if ((v_config_word & 0x1000) == 0) {
      DAT_00fd76 = DAT_00fd76 & 0xfffe;
    }
    else {
      DAT_00fd76 = DAT_00fd76 | 1;
    }
  }
  else {
    DAT_00fd76 = DAT_00fd76 & 0xfffe | (PSW & 8) >> 3 ^ 1;
  }
  v_trans_mode = (v_config_word & 1) != 0;
  if ((v_config_word & 2) != 0) {
    v_trans_mode = v_trans_mode | 2;
  }
  DAT_00cbbb = (v_config_word & 4) != 0;
  if ((v_config_word & 8) != 0) {
    DAT_00cbbb = DAT_00cbbb | 2;
  }
  DAT_00cbbc = (v_config_word & 0x100) != 0;
  if ((v_config_word & 0x200) != 0) {
    DAT_00cbbc = DAT_00cbbc | 2;
  }
  DAT_00cbb9 = (v_config_word & 0x400) != 0;
  if ((v_config_word & 0x800) != 0) {
    DAT_00cbb9 = DAT_00cbb9 | 2;
  }
  if (v_trans_mode == 3) {
    v_trans_mode = 1;
  }
  if ((v_trans_mode == 1) || (v_trans_mode == 3)) {
    v_start_gear_flags = v_start_gear_flags | 0x80;
  }
  else {
    v_start_gear_flags = v_start_gear_flags & 0xff7f;
  }
  if (DAT_00cbb9 == 1) {
    DAT_00fd74 = DAT_00fd74 | 0x800;
  }
  else {
    if (DAT_00cbb9 == 3) {
      DAT_00fd74 = DAT_00fd74 | 0x1800;
      goto LAB_0d3e80;
    }
    DAT_00fd74 = DAT_00fd74 & 0xf7ff;
  }
  DAT_00fd74 = DAT_00fd74 & 0xefff;
LAB_0d3e80:
  if ((v_trans_mode == 0) && (DAT_00cbbb == 1)) {
    DAT_00fd74 = DAT_00fd74 | 0x400;
  }
  else {
    DAT_00fd74 = DAT_00fd74 & 0xfbff;
  }
  can_netcfg_from_flash();
  can_flag_fd36_67();
  if ((bRam090110 == (byte)~bRam090111) && (cVar1 = sys_variant_check(bRam090110), cVar1 != '\0')) {
    DAT_00fd74 = DAT_00fd74 | 0x80;
    v_sys_mode = v_sys_mode & 0xef;
  }
  else {
    DAT_00fd74 = DAT_00fd74 & 0xff7f;
    v_sys_mode = v_sys_mode | 0x10;
  }
  sys_config_cal_830();
  return;
}


/* ---- disassembly ----
0d3cdc  bclr 0xfd74.0x6
0d3cde  jnb 0xfd84.0x4,0x0d3d22
0d3ce2  jnb 0xfd84.0x6,0x0d3cf8
0d3ce6  mov r12,0xf68e
0d3cea  mov r13,0xf690
0d3cee  mov r14,r13
0d3cf0  shl r14,#0xe
0d3cf2  or r12,r14
0d3cf4  shr r13,#0x2
0d3cf6  jmpr cc_UC,0x0d3d00
0d3cf8  LAB_0d3cf8: mov r12,0xe76e
0d3cfc  mov r13,0xe770
0d3d00  LAB_0d3d00: mov r14,r12
0d3d02  mov r15,r13
0d3d04  add r14,#0x9e
0d3d08  addc r15,#0x0
0d3d0a  exts r15, #0x1
0d3d0c  movb RL1,[r14]
0d3d0e  movb 0xcbbd,RL1
0d3d12  add r12,#0x9f
0d3d16  addc r13,#0x0
0d3d18  exts r13, #0x1
0d3d1a  movb RL2,[r12]
0d3d1c  movb 0xcbbe,RL2
0d3d20  jmpr cc_UC,0x0d3d2a
0d3d22  LAB_0d3d22: movb 0xcbbe,0xff1e
0d3d26  movb 0xcbbd,0xff1e
0d3d2a  LAB_0d3d2a: movb RL1,0xcbbd
0d3d2e  cmpb RL1,#0xff
0d3d32  jmpr cc_NE,0x0d3d3e
0d3d34  movb RL2,0xcbbe
0d3d38  cmpb RL2,#0xff
0d3d3c  jmpr cc_EQ,0x0d3d52
0d3d3e  LAB_0d3d3e: bset 0xfd74.0x6
0d3d40  movbz r12,0xcbbd
0d3d44  shl r12,#0x8
0d3d46  movbz r13,0xcbbe
0d3d4a  add r12,r13
0d3d4c  mov 0xe67e,r12
0d3d50  jmpr cc_UC,0x0d3d56
0d3d52  LAB_0d3d52: mov 0xe67e,0xff1c
0d3d56  LAB_0d3d56: mov r12,0xe67e
0d3d5a  jnb r12.0x4,0x0d3d62
0d3d5e  bset 0xfd74.0x8
0d3d60  jmpr cc_UC,0x0d3d64
0d3d62  LAB_0d3d62: bclr 0xfd74.0x8
0d3d64  LAB_0d3d64: mov r12,0xe67e
0d3d68  jnb r12.0x5,0x0d3d70
0d3d6c  bset 0xfd74.0x9
0d3d6e  jmpr cc_UC,0x0d3d72
0d3d70  LAB_0d3d70: bclr 0xfd74.0x9
0d3d72  LAB_0d3d72: mov r12,0xe67e
0d3d76  jnb r12.0xd,0x0d3d7e
0d3d7a  bset 0xfd74.0xf
0d3d7c  jmpr cc_UC,0x0d3d80
0d3d7e  LAB_0d3d7e: bclr 0xfd74.0xf
0d3d80  LAB_0d3d80: mov r12,0xe67e
0d3d84  jnb r12.0xe,0x0d3d8c
0d3d88  bset 0xfd74.0xe
0d3d8a  jmpr cc_UC,0x0d3d8e
0d3d8c  LAB_0d3d8c: bclr 0xfd74.0xe
0d3d8e  LAB_0d3d8e: mov r12,0xe67e
0d3d92  jnb r12.0xf,0x0d3d9a
0d3d96  bset 0xfd74.0xd
0d3d98  jmpr cc_UC,0x0d3d9c
0d3d9a  LAB_0d3d9a: bclr 0xfd74.0xd
0d3d9c  LAB_0d3d9c: movb RL1,0x4e3
0d3da0  jmpr cc_EQ,0x0d3dac
0d3da2  movb RL2,0x408
0d3da6  bmovn 0xfd76.0x0,0xff10.0x3
0d3daa  jmpr cc_UC,0x0d3dba
0d3dac  LAB_0d3dac: mov r12,0xe67e
0d3db0  jnb r12.0xc,0x0d3db8
0d3db4  bset 0xfd76.0x0
0d3db6  jmpr cc_UC,0x0d3dba
0d3db8  LAB_0d3db8: bclr 0xfd76.0x0
0d3dba  LAB_0d3dba: mov r12,0xe67e
0d3dbe  jnb r12.0x0,0x0d3dca
0d3dc2  movb RL1,#0x1
0d3dc4  movb 0xcbba,RL1
0d3dc8  jmpr cc_UC,0x0d3dce
0d3dca  LAB_0d3dca: movb 0xcbba,0xff1c
0d3dce  LAB_0d3dce: mov r12,0xe67e
0d3dd2  jnb r12.0x1,0x0d3ddc
0d3dd6  movb RL1,#0x2
0d3dd8  orb 0xcbba,RL1
0d3ddc  LAB_0d3ddc: mov r12,0xe67e
0d3de0  jnb r12.0x2,0x0d3dec
0d3de4  movb RL1,#0x1
0d3de6  movb 0xcbbb,RL1
0d3dea  jmpr cc_UC,0x0d3df0
0d3dec  LAB_0d3dec: movb 0xcbbb,0xff1c
0d3df0  LAB_0d3df0: mov r12,0xe67e
0d3df4  jnb r12.0x3,0x0d3dfe
0d3df8  movb RL1,#0x2
0d3dfa  orb 0xcbbb,RL1
0d3dfe  LAB_0d3dfe: mov r12,0xe67e
0d3e02  jnb r12.0x8,0x0d3e0e
0d3e06  movb RL1,#0x1
0d3e08  movb 0xcbbc,RL1
0d3e0c  jmpr cc_UC,0x0d3e12
0d3e0e  LAB_0d3e0e: movb 0xcbbc,0xff1c
0d3e12  LAB_0d3e12: mov r12,0xe67e
0d3e16  jnb r12.0x9,0x0d3e20
0d3e1a  movb RL1,#0x2
0d3e1c  orb 0xcbbc,RL1
0d3e20  LAB_0d3e20: mov r12,0xe67e
0d3e24  jnb r12.0xa,0x0d3e30
0d3e28  movb RL1,#0x1
0d3e2a  movb 0xcbb9,RL1
0d3e2e  jmpr cc_UC,0x0d3e34
0d3e30  LAB_0d3e30: movb 0xcbb9,0xff1c
0d3e34  LAB_0d3e34: mov r12,0xe67e
0d3e38  jnb r12.0xb,0x0d3e42
0d3e3c  movb RL1,#0x2
0d3e3e  orb 0xcbb9,RL1
0d3e42  LAB_0d3e42: movb RL1,0xcbba
0d3e46  cmpb RL1,#0x3
0d3e48  jmpr cc_NE,0x0d3e50
0d3e4a  movb RL2,#0x1
0d3e4c  movb 0xcbba,RL2
0d3e50  LAB_0d3e50: movb RL1,0xcbba
0d3e54  cmpb RL1,#0x1
0d3e56  jmpr cc_EQ,0x0d3e5c
0d3e58  cmpb RL1,#0x3
0d3e5a  jmpr cc_NE,0x0d3e60
0d3e5c  LAB_0d3e5c: bset 0xfdc4.0x7
0d3e5e  jmpr cc_UC,0x0d3e62
0d3e60  LAB_0d3e60: bclr 0xfdc4.0x7
0d3e62  LAB_0d3e62: movb RL1,0xcbb9
0d3e66  cmpb RL1,#0x1
0d3e68  jmpr cc_NE,0x0d3e6e
0d3e6a  bset 0xfd74.0xb
0d3e6c  jmpr cc_UC,0x0d3e7e
0d3e6e  LAB_0d3e6e: movb RL1,0xcbb9
0d3e72  cmpb RL1,#0x3
0d3e74  jmpr cc_NE,0x0d3e7c
0d3e76  bset 0xfd74.0xb
0d3e78  bset 0xfd74.0xc
0d3e7a  jmpr cc_UC,0x0d3e80
0d3e7c  LAB_0d3e7c: bclr 0xfd74.0xb
0d3e7e  LAB_0d3e7e: bclr 0xfd74.0xc
0d3e80  LAB_0d3e80: movb RL1,0xcbba
0d3e84  jmpr cc_NE,0x0d3e92
0d3e86  movb RL2,0xcbbb
0d3e8a  cmpb RL2,#0x1
0d3e8c  jmpr cc_NE,0x0d3e92
0d3e8e  bset 0xfd74.0xa
0d3e90  jmpr cc_UC,0x0d3e94
0d3e92  LAB_0d3e92: bclr 0xfd74.0xa
0d3e94  LAB_0d3e94: calls 0x0b2598
0d3e98  calls 0x0aff44
0d3e9c  movb RL1,0x8110
0d3ea0  movb RL2,0x8111
0d3ea4  cplb RL2
0d3ea6  cmpb RL1,RL2
0d3ea8  jmpr cc_NE,0x0d3ec0
0d3eaa  movbz r12,RL1
0d3eac  calls 0x0d3eea
0d3eb0  cmpb RL4,#0x0
0d3eb2  jmpr cc_EQ,0x0d3ec0
0d3eb4  bset 0xfd74.0x7
0d3eb6  movb RL1,#0xef
0d3eba  andb 0xce0c,RL1
0d3ebe  jmpr cc_UC,0x0d3eca
0d3ec0  LAB_0d3ec0: bclr 0xfd74.0x7
0d3ec2  movb RL1,#0x10
0d3ec6  orb 0xce0c,RL1
0d3eca  LAB_0d3eca: calls 0x0d3f38
0d3ece  rets
*/
