// imm_diag_outcode_req @ 0b5022  (398 bytes)

/* Diagnostic PATS outcode request service: require 0xE2C0==0 & 0xD7DD=='3', step PRNG & fill
   0xD7C4..C6 via 0b5f58 */

undefined4 imm_diag_outcode_req(void)

{
  undefined2 uVar1;
  undefined2 uVar2;
  char cVar3;
  undefined1 uVar4;
  ushort uVar5;
  undefined1 auStack_4 [2];
  
  cVar3 = v_rpm_u8;
  if (cVar3 == '\0') {
    cVar3 = v_imm_sec_mode_nvm;
    if (cVar3 == '3') {
      if (*(char *)((uint3)(DAT_000212 + 4) +
                   (uint3)(DAT_000214 + (ushort)(0xfffb < DAT_000212)) * 0x10000) == -1) {
        DAT_00d7c4._0_1_ = 0;
        DAT_00d7c6._1_1_ = 0;
        DAT_00d7c6._0_1_ = 0;
        DAT_00d7c4._1_1_ = 0;
      }
      else {
        cVar3 = DAT_00d7e1;
        if (cVar3 == '\0') {
          imm_seed_step_save();
          DAT_00d7c4._0_1_ = 1;
          uVar4 = DAT_00d7e2;
          imm_outcode_mix(uVar4,*(undefined1 *)
                                 ((uint3)(DAT_000212 + 2) +
                                 (uint3)(DAT_000214 + (ushort)(0xfffd < DAT_000212)) * 0x10000),
                          *(undefined1 *)
                           ((uint3)(DAT_000212 + 3) +
                           (uint3)(DAT_000214 + (ushort)(0xfffc < DAT_000212)) * 0x10000));
          uVar4 = DAT_00d7fb;
          DAT_00d7c4._1_1_ = uVar4;
          uVar4 = DAT_00d7fa;
          DAT_00d7c6._0_1_ = uVar4;
          uVar4 = DAT_00d7f9;
          DAT_00d7c6._1_1_ = uVar4;
          nvm_eeprom_write_field(0xd7dd,auStack_4,1);
          nvm_eeprom_write_field(0xd7df,auStack_4,1);
          nvm_eeprom_write_field(0xd7e0,auStack_4,1);
          imm_retry_lockout_chk();
        }
        else {
          v_kwp_nrc = 0x22;
        }
      }
    }
    else if (cVar3 == 'U') {
      uVar5 = v_imm_ctrl_flags;
      if ((uVar5 & 2) == 0) {
        DAT_00d7c4._0_1_ = 1;
        uVar4 = DAT_00d7e2;
        imm_outcode_mix(uVar4,*(undefined1 *)
                               ((uint3)(DAT_000212 + 2) +
                               (uint3)(DAT_000214 + (ushort)(0xfffd < DAT_000212)) * 0x10000),
                        *(undefined1 *)
                         ((uint3)(DAT_000212 + 3) +
                         (uint3)(DAT_000214 + (ushort)(0xfffc < DAT_000212)) * 0x10000));
        uVar4 = DAT_00d7fb;
        DAT_00d7c4._1_1_ = uVar4;
        uVar4 = DAT_00d7fa;
        DAT_00d7c6._0_1_ = uVar4;
        uVar4 = DAT_00d7f9;
        DAT_00d7c6._1_1_ = uVar4;
        imm_retry_lockout_chk();
      }
      else {
        v_kwp_nrc = 0x22;
      }
    }
    else {
      v_kwp_nrc = 0x22;
    }
  }
  else {
    v_kwp_nrc = 0x22;
  }
  uVar1 = DAT_00d7c4;
  uVar2 = DAT_00d7c6;
  return CONCAT22(uVar2,uVar1);
}


/* ---- disassembly ----
0b5022  mov [-r0],r6
0b5024  sub r0,#0x2
0b5026  movb RL4,0xe2c0
0b502a  cmpb RL4,#0x0
0b502c  jmpa cc_NE,0x0b519a
0b5030  movb RL5,0xd7dd
0b5034  cmpb RL5,#0x33
0b5038  jmpr cc_EQ,0x0b5044
0b503a  cmpb RL5,#0x55
0b503e  jmpr cc_EQ,0x0b5120
0b5040  jmpa cc_UC,0x0b5190
0b5044  LAB_0b5044: extp 0x0, #0x1
0b5048  mov r4,0x212
0b504c  extp 0x0, #0x1
0b5050  mov r5,0x214
0b5054  add r4,#0x4
0b5056  addc r5,#0x0
0b5058  exts r5, #0x1
0b505a  movb RL3,[r4]
0b505c  cmpb RL3,#0xff
0b5060  jmpr cc_NE,0x0b5076
0b5062  movb 0xd7c4,0xff1c
0b5066  movb 0xd7c7,0xff1c
0b506a  movb 0xd7c6,0xff1c
0b506e  movb 0xd7c5,0xff1c
0b5072  jmpa cc_UC,0x0b51a2
0b5076  LAB_0b5076: movb RL4,0xd7e1
0b507a  cmpb RL4,#0x0
0b507c  jmpr cc_NE,0x0b5116
0b507e  calls 0x0b5570
0b5082  movb RL4,#0x1
0b5084  movb 0xd7c4,RL4
0b5088  extp 0x0, #0x1
0b508c  mov r4,0x212
0b5090  extp 0x0, #0x1
0b5094  mov r5,0x214
0b5098  add r4,#0x2
0b509a  addc r5,#0x0
0b509c  exts r5, #0x1
0b509e  movb RL3,[r4]
0b50a0  movb [r0],RL3
0b50a2  extp 0x0, #0x1
0b50a6  mov r4,0x212
0b50aa  extp 0x0, #0x1
0b50ae  mov r5,0x214
0b50b2  add r4,#0x3
0b50b4  addc r5,#0x0
0b50b6  exts r5, #0x1
0b50b8  movb RL6,[r4]
0b50ba  movbz r12,0xd7e2
0b50be  movbz r13,RL3
0b50c0  movbz r14,RL6
0b50c2  calls 0x0b5f58
0b50c6  movb RL4,0xd7fb
0b50ca  movb 0xd7c5,RL4
0b50ce  movb RL5,0xd7fa
0b50d2  movb 0xd7c6,RL5
0b50d6  movb RL3,0xd7f9
0b50da  movb 0xd7c7,RL3
0b50de  movb RL2,#0x55
0b50e2  movb [r0],RL2
0b50e4  mov r12,#0xd7dd
0b50e8  mov r13,r0
0b50ea  mov r14,#0x1
0b50ec  calls 0x09aad2
0b50f0  movb [r0],0x1d32
0b50f4  mov r12,#0xd7df
0b50f8  mov r13,r0
0b50fa  mov r14,#0x1
0b50fc  calls 0x09aad2
0b5100  movb RL4,#0x0
0b5102  movb [r0],RL4
0b5104  mov r12,#0xd7e0
0b5108  mov r13,r0
0b510a  mov r14,#0x1
0b510c  calls 0x09aad2
0b5110  calls 0x0b542a
0b5114  jmpr cc_UC,0x0b51a2
0b5116  LAB_0b5116: movb RL4,#0x22
0b511a  movb 0xc061,RL4
0b511e  jmpr cc_UC,0x0b51a2
0b5120  LAB_0b5120: jb 0xfdec.0x1,0x0b5186
0b5124  movb RL4,#0x1
0b5126  movb 0xd7c4,RL4
0b512a  extp 0x0, #0x1
0b512e  mov r4,0x212
0b5132  extp 0x0, #0x1
0b5136  mov r5,0x214
0b513a  add r4,#0x2
0b513c  addc r5,#0x0
0b513e  exts r5, #0x1
0b5140  movb RL3,[r4]
0b5142  movb [r0],RL3
0b5144  extp 0x0, #0x1
0b5148  mov r4,0x212
0b514c  extp 0x0, #0x1
0b5150  mov r5,0x214
0b5154  add r4,#0x3
0b5156  addc r5,#0x0
0b5158  exts r5, #0x1
0b515a  movb RL6,[r4]
0b515c  movbz r12,0xd7e2
0b5160  movbz r13,RL3
0b5162  movbz r14,RL6
0b5164  calls 0x0b5f58
0b5168  movb RL4,0xd7fb
0b516c  movb 0xd7c5,RL4
0b5170  movb RL5,0xd7fa
0b5174  movb 0xd7c6,RL5
0b5178  movb RL3,0xd7f9
0b517c  movb 0xd7c7,RL3
0b5180  calls 0x0b542a
0b5184  jmpr cc_UC,0x0b51a2
0b5186  LAB_0b5186: movb RL4,#0x22
0b518a  movb 0xc061,RL4
0b518e  jmpr cc_UC,0x0b51a2
0b5190  LAB_0b5190: movb RL4,#0x22
0b5194  movb 0xc061,RL4
0b5198  jmpr cc_UC,0x0b51a2
0b519a  LAB_0b519a: movb RL4,#0x22
0b519e  movb 0xc061,RL4
0b51a2  LAB_0b51a2: mov r4,0xd7c4
0b51a6  mov r5,0xd7c6
0b51aa  add r0,#0x2
0b51ac  mov r6,[r0+]
0b51ae  rets
*/
