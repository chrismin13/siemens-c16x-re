// imm_diag_outcode_verify @ 0b4e24  (198 bytes)

/* Diagnostic PATS incode verification service: require engine stopped (0xE2C0==0) & 0xD7DD=='U',
   check 2-byte response via 0b5f58 (else NRC 0x22) */

void imm_diag_outcode_verify(void)

{
  ushort uVar1;
  short sVar2;
  char cVar3;
  undefined1 uVar4;
  byte bVar5;
  undefined1 auStack_6 [2];
  
  cVar3 = v_rpm_u8;
  if (cVar3 != '\0') {
    v_kwp_nrc = 0x22;
    return;
  }
  cVar3 = v_imm_sec_mode_nvm;
  if ((cVar3 != 'U') || (uVar1 = v_imm_ctrl_flags, (uVar1 & 2) != 0)) {
    v_kwp_nrc = 0x22;
    return;
  }
  uVar4 = DAT_00d7e2;
  imm_outcode_mix(uVar4,*(undefined1 *)((uint3)DAT_000212 + (uint3)DAT_000214 * 0x10000),
                  *(undefined1 *)
                   ((uint3)(DAT_000212 + 1) + (uint3)(DAT_000214 + (0xfffe < DAT_000212)) * 0x10000)
                 );
  uVar1 = v_kwp_buf_ptr;
  sVar2 = v_kwp_buf_ptr;
  v_kwp_buf_ptr = sVar2 + 1;
  cVar3 = DAT_00d7fa;
  if (*(char *)((uint3)(uVar1 & 0x3fff) + 0xf0000) == cVar3) {
    uVar1 = v_kwp_buf_ptr;
    cVar3 = DAT_00d7f9;
    if (*(char *)((uint3)(uVar1 & 0x3fff) + 0xf0000) == cVar3) {
      nvm_eeprom_write_field(0xd7dd,auStack_6,1);
      bVar5 = DAT_00d7f7;
      DAT_00d7f7 = bVar5 | 2;
      DAT_00d7e8 = 6;
      bVar5 = DAT_00d7f8;
      DAT_00d7f8 = bVar5 | 2;
      uVar1 = DAT_00fdaa;
      if ((uVar1 & 0x4000) == 0) {
        imm_lockout_arm();
      }
      goto LAB_0b4eca;
    }
  }
  uVar4 = DAT_00d7e0;
  nvm_eeprom_write_field(0xd7e0,auStack_6,1);
  imm_retry_lockout_chk();
LAB_0b4eca:
  v_kwp_nrc = 0;
  return;
}


/* ---- disassembly ----
0b4e24  mov [-r0],r7
0b4e26  mov [-r0],r6
0b4e28  sub r0,#0x2
0b4e2a  movb RL4,0xe2c0
0b4e2e  cmpb RL4,#0x0
0b4e30  jmpr cc_NE,0x0b4eda
0b4e32  movb RL5,0xd7dd
0b4e36  cmpb RL5,#0x55
0b4e3a  jmpr cc_NE,0x0b4ed0
0b4e3c  jb 0xfdec.0x1,0x0b4ed0
0b4e40  extp 0x0, #0x1
0b4e44  mov r4,0x212
0b4e48  extp 0x0, #0x1
0b4e4c  mov r5,0x214
0b4e50  exts r5, #0x1
0b4e52  movb RL6,[r4]
0b4e54  add r4,#0x1
0b4e56  addc r5,#0x0
0b4e58  exts r5, #0x1
0b4e5a  movb RL7,[r4]
0b4e5c  movbz r12,0xd7e2
0b4e60  movbz r13,RL6
0b4e62  movbz r14,RL7
0b4e64  calls 0x0b5f58
0b4e68  mov r4,0xc0f6
0b4e6c  sub 0xc0f6,0xff1e
0b4e70  movb RL5,[r4]
0b4e72  cmpb RL5,0xd7fa
0b4e76  jmpr cc_NE,0x0b4eb2
0b4e78  mov r4,0xc0f6
0b4e7c  movb RL5,[r4]
0b4e7e  cmpb RL5,0xd7f9
0b4e82  jmpr cc_NE,0x0b4eb2
0b4e84  movb RL4,#0xaa
0b4e88  movb [r0],RL4
0b4e8a  mov r12,#0xd7dd
0b4e8e  mov r13,r0
0b4e90  mov r14,#0x1
0b4e92  calls 0x09aad2
0b4e96  movb RL4,#0x2
0b4e98  orb 0xd7f7,RL4
0b4e9c  movb RL4,#0x6
0b4e9e  movb 0xd7e8,RL4
0b4ea2  movb RL5,#0x2
0b4ea4  orb 0xd7f8,RL5
0b4ea8  jb 0xfdaa.0xe,0x0b4eca
0b4eac  calls 0x0b5404
0b4eb0  jmpr cc_UC,0x0b4eca
0b4eb2  LAB_0b4eb2: movb RL4,0xd7e0
0b4eb6  addb RL4,#0x1
0b4eb8  movb [r0],RL4
0b4eba  mov r12,#0xd7e0
0b4ebe  mov r13,r0
0b4ec0  mov r14,#0x1
0b4ec2  calls 0x09aad2
0b4ec6  calls 0x0b542a
0b4eca  LAB_0b4eca: movb 0xc061,0xff1c
0b4ece  jmpr cc_UC,0x0b4ee2
0b4ed0  LAB_0b4ed0: movb RL4,#0x22
0b4ed4  movb 0xc061,RL4
0b4ed8  jmpr cc_UC,0x0b4ee2
0b4eda  LAB_0b4eda: movb RL4,#0x22
0b4ede  movb 0xc061,RL4
0b4ee2  LAB_0b4ee2: add r0,#0x2
0b4ee4  mov r6,[r0+]
0b4ee6  mov r7,[r0+]
0b4ee8  rets
*/
