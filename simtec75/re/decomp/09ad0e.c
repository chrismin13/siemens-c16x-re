// sys_crc_check_a @ 09ad0e  (804 bytes)

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* idle-hook incremental CRC-16/ARC: 3 jobs with state in 0xF3B0: boot-block record 0x003EE4 (page
   0, 10 B/step, bits 11-14), program record 0x90010 (40 B/step, bits 5-9), calibration record
   0x73EE0 (10 B/step, bits 0-4; 'OK' marker 0x73EFE) */

void sys_crc_check_a(void)

{
  ushort uVar1;
  ushort uVar2;
  short sVar3;
  
  if ((v_crc_status & 0x1000) == 0) {
    if ((v_crc_status & 0x800) != 0) {
      uVar1 = *(ushort *)(uint3)((ushort)v_crc_range_idx * 8 + 0x3eec & 0x3fff);
      uVar2 = uVar1 - DAT_00c18c;
      sVar3 = (*(short *)(uint3)((ushort)v_crc_range_idx * 8 + 0x3eee & 0x3fff) - DAT_00c18e) -
              (ushort)(uVar1 < DAT_00c18c);
      if (uVar2 < 0xb) {
        sys_crc_check_b(0xc18c,0xc184,uVar2 + 1,sVar3);
        v_crc_range_idx = v_crc_range_idx + 1;
        if (v_crc_range_idx < DAT_003ee6) {
          DAT_00c18c = *(ushort *)(uint3)((short)&DAT_073ee8 + (ushort)v_crc_range_idx * 8 & 0x3fff)
          ;
          DAT_00c18e = *(short *)(uint3)((short)&DAT_073eea + (ushort)v_crc_range_idx * 8 & 0x3fff);
        }
        else if (DAT_00c184 == DAT_003ee4) {
          v_crc_status = v_crc_status & 0xf7ff | 0x2400;
        }
        else {
          v_crc_status = v_crc_status & 0xf3ff | 0x2000;
        }
      }
      else {
        sys_crc_check_b(0xc18c,0xc184,10,sVar3);
      }
    }
  }
  else {
    if (DAT_003eee + 1U == (ushort)(DAT_003eec != -1) && DAT_003eec == -1) {
      v_crc_status = v_crc_status & 0x83ff | 0x6000;
    }
    else {
      DAT_00c18c = DAT_003ee8;
      DAT_00c18e = DAT_003eea;
      DAT_00c184 = DAT_003fe6;
      v_crc_status = v_crc_status & 0x83ff | 0x800;
    }
    v_crc_range_idx = 0;
  }
  if ((v_crc_status & 0x80) == 0) {
    if ((v_crc_status & 0x40) != 0) {
      uVar1 = *(ushort *)((uint3)DAT_00c19b * 8 + 0x90018);
      uVar2 = uVar1 - v_crc_prog_ptr;
      sVar3 = (*(short *)((uint3)DAT_00c19b * 8 + 0x9001a) - DAT_00c18a) -
              (ushort)(uVar1 < v_crc_prog_ptr);
      if (uVar2 < 0x29) {
        sys_crc_check_b(0xc188,0xc182,uVar2 + 1,sVar3);
        DAT_00c19b = DAT_00c19b + 1;
        if (DAT_00c19b < bRam090012) {
          v_crc_prog_ptr = *(ushort *)((uint3)DAT_00c19b * 8 + 0x90014);
          DAT_00c18a = *(short *)((uint3)DAT_00c19b * 8 + 0x90016);
        }
        else if (v_crc_prog == sRam090010) {
          v_crc_status = v_crc_status & 0xffbf | 0x120;
        }
        else {
          v_crc_status = v_crc_status & 0xff9f | 0x100;
        }
      }
      else {
        sys_crc_check_b(0xc188,0xc182,0x28,sVar3);
      }
    }
  }
  else {
    if (DAT_09001a + 1U == (ushort)(DAT_090018 != -1) && DAT_090018 == -1) {
      v_crc_status = v_crc_status & 0xfc1f | 0x300;
    }
    else {
      v_crc_prog_ptr = uRam090014;
      DAT_00c18a = sRam090016;
      v_crc_prog = (ushort)*(byte *)((uint3)uRam090440 + (uint3)uRam090442 * 0x10000) +
                   (ushort)*(byte *)((uint3)(uRam090440 + 1) +
                                    (uint3)(uRam090442 + (0xfffe < uRam090440)) * 0x10000) * 0x100;
      v_crc_status = v_crc_status & 0xfc1f | 0x40;
    }
    DAT_00c19b = 0;
  }
  if ((v_crc_status & 4) != 0) {
    uVar1 = v_crc_status & 0xffe0;
    if (DAT_073eea + 1U == (ushort)(DAT_073ee8 != -1) && DAT_073ee8 == -1) {
      v_crc_status = uVar1 | 0x18;
    }
    else if (c_cal_ok_marker == -1) {
      v_crc_status = uVar1 | 8;
    }
    else {
      DAT_00c190 = DAT_073ee4;
      DAT_00c192 = DAT_073ee6;
      DAT_00c186 = (ushort)*(byte *)((uint3)uRam090464 + (uint3)uRam090466 * 0x10000) +
                   (ushort)*(byte *)((uint3)(uRam090464 + 1) +
                                    (uint3)(uRam090466 + (0xfffe < uRam090464)) * 0x10000) * 0x100;
      v_crc_status = uVar1 | 2;
    }
    DAT_00c19c = 0;
    return;
  }
  if ((v_crc_status & 2) != 0) {
    uVar1 = *(ushort *)((uint3)DAT_00c19c * 8 + 0x73ee8);
    uVar2 = uVar1 - DAT_00c190;
    sVar3 = (*(short *)((uint3)DAT_00c19c * 8 + 0x73eea) - DAT_00c192) -
            (ushort)(uVar1 < DAT_00c190);
    if (10 < uVar2) {
      sys_crc_check_b(0xc190,0xc186,10,sVar3);
      return;
    }
    sys_crc_check_b(0xc190,0xc186,uVar2 + 1,sVar3);
    DAT_00c19c = DAT_00c19c + 1;
    if (DAT_00c19c < DAT_073ee2) {
      DAT_00c190 = *(undefined2 *)((uint3)DAT_00c19c * 8 + 0x73ee4);
      DAT_00c192 = *(undefined2 *)((uint3)DAT_00c19c * 8 + 0x73ee6);
      return;
    }
    if (DAT_00c186 == _c_cal_crc_record) {
      v_crc_status = v_crc_status & 0xfffd | 9;
      return;
    }
    v_crc_status = v_crc_status & 0xfffc | 8;
  }
  return;
}


/* ---- disassembly ----
09ad0e  mov r12,0xf3b0
09ad12  jnb r12.0xc,0x09ad6e
09ad16  mov r13,#0x83ff
09ad1a  and 0xf3b0,r13
09ad1e  extp 0x0, #0x2
09ad22  mov r12,0x3eec
09ad26  mov r13,0x3eee
09ad2a  sub r12,#0xffff
09ad2e  subc r13,#0xffff
09ad32  jmpr cc_EQ,0x09ad5e
09ad34  extp 0x0, #0x2
09ad38  mov r12,0x3ee8
09ad3c  mov r13,0x3eea
09ad40  mov 0xc18c,r12
09ad44  mov 0xc18e,r13
09ad48  extp 0x0, #0x1
09ad4c  mov r14,0x3fe6
09ad50  mov 0xc184,r14
09ad54  mov r15,#0x800
09ad58  or 0xf3b0,r15
09ad5c  jmpr cc_UC,0x09ad66
09ad5e  LAB_09ad5e: mov r12,#0x6000
09ad62  or 0xf3b0,r12
09ad66  LAB_09ad66: movb 0xc19a,0xff1c
09ad6a  jmpa cc_UC,0x09ae18
09ad6e  LAB_09ad6e: mov r12,0xf3b0
09ad72  jnb r12.0xb,0x09ae18
09ad76  movbz r13,0xc19a
09ad7a  shl r13,#0x3
09ad7c  extp 0x0, #0x2
09ad80  mov r14,[r13+#0x3eec]
09ad84  mov r15,[r13+#0x3eee]
09ad88  sub r14,0xc18c
09ad8c  subc r15,0xc18e
09ad90  mov r12,r14
09ad92  cmp r12,#0xa
09ad96  jmpr cc_ULE,0x09ada8
09ad98  mov r12,#0xc18c
09ad9c  mov r13,#0xc184
09ada0  mov r14,#0xa
09ada2  calls 0x09b032
09ada6  jmpr cc_UC,0x09ae18
09ada8  LAB_09ada8: mov r13,r12
09adaa  mov r12,#0xc18c
09adae  mov r14,r13
09adb0  mov r13,#0xc184
09adb4  add r14,#0x1
09adb6  calls 0x09b032
09adba  subb 0xc19a,0xff1e
09adbe  movb RL1,0xc19a
09adc2  extp 0x0, #0x1
09adc6  movb RL2,0x3ee6
09adca  cmpb RL1,RL2
09adcc  jmpr cc_NC,0x09ade8
09adce  movbz r12,RL1
09add0  shl r12,#0x3
09add2  extp 0x0, #0x2
09add6  mov r13,[r12+#0x3ee8]
09adda  mov r14,[r12+#0x3eea]
09adde  mov 0xc18c,r13
09ade2  mov 0xc18e,r14
09ade6  jmpr cc_UC,0x09ae18
09ade8  LAB_09ade8: mov r12,0xc184
09adec  extp 0x0, #0x1
09adf0  cmp r12,0x3ee4
09adf4  jmpr cc_NE,0x09ae08
09adf6  mov r13,#0xf7ff
09adfa  and 0xf3b0,r13
09adfe  mov r13,#0x2400
09ae02  or 0xf3b0,r13
09ae06  jmpr cc_UC,0x09ae18
09ae08  LAB_09ae08: mov r12,#0xf3ff
09ae0c  and 0xf3b0,r12
09ae10  mov r12,#0x2000
09ae14  or 0xf3b0,r12
09ae18  LAB_09ae18: mov r12,0xf3b0
09ae1c  jnb r12.0x7,0x09ae84
09ae20  mov r13,#0xfc1f
09ae24  and 0xf3b0,r13
09ae28  mov r12,0x8018
09ae2c  mov r13,0x801a
09ae30  sub r12,#0xffff
09ae34  subc r13,#0xffff
09ae38  jmpr cc_EQ,0x09ae74
09ae3a  mov r12,0x8014
09ae3e  mov r13,0x8016
09ae42  mov 0xc188,r12
09ae46  mov 0xc18a,r13
09ae4a  mov r14,0x8440
09ae4e  mov r15,0x8442
09ae52  exts r15, #0x1
09ae54  movb RL1,[r14]
09ae56  movbz r1,RL1
09ae58  add r14,#0x1
09ae5a  addc r15,#0x0
09ae5c  exts r15, #0x1
09ae5e  movb RL2,[r14]
09ae60  movbz r14,RL2
09ae62  shl r14,#0x8
09ae64  add r1,r14
09ae66  mov 0xc182,r1
09ae6a  mov r14,#0x40
09ae6e  or 0xf3b0,r14
09ae72  jmpr cc_UC,0x09ae7c
09ae74  LAB_09ae74: mov r12,#0x300
09ae78  or 0xf3b0,r12
09ae7c  LAB_09ae7c: movb 0xc19b,0xff1c
09ae80  jmpa cc_UC,0x09af20
09ae84  LAB_09ae84: mov r12,0xf3b0
09ae88  jnb r12.0x6,0x09af20
09ae8c  movbz r13,0xc19b
09ae90  shl r13,#0x3
09ae92  mov r14,[r13+#0x8018]
09ae96  mov r15,[r13+#0x801a]
09ae9a  sub r14,0xc188
09ae9e  subc r15,0xc18a
09aea2  mov r12,r14
09aea4  cmp r12,#0x28
09aea8  jmpr cc_ULE,0x09aebc
09aeaa  mov r12,#0xc188
09aeae  mov r13,#0xc182
09aeb2  mov r14,#0x28
09aeb6  calls 0x09b032
09aeba  jmpr cc_UC,0x09af20
09aebc  LAB_09aebc: mov r13,r12
09aebe  mov r12,#0xc188
09aec2  mov r14,r13
09aec4  mov r13,#0xc182
09aec8  add r14,#0x1
09aeca  calls 0x09b032
09aece  subb 0xc19b,0xff1e
09aed2  movb RL1,0xc19b
09aed6  movb RL2,0x8012
09aeda  cmpb RL1,RL2
09aedc  jmpr cc_NC,0x09aef4
09aede  movbz r12,RL1
09aee0  shl r12,#0x3
09aee2  mov r13,[r12+#0x8014]
09aee6  mov r14,[r12+#0x8016]
09aeea  mov 0xc188,r13
09aeee  mov 0xc18a,r14
09aef2  jmpr cc_UC,0x09af20
09aef4  LAB_09aef4: mov r12,0xc182
09aef8  cmp r12,0x8010
09aefc  jmpr cc_NE,0x09af10
09aefe  mov r13,#0xffbf
09af02  and 0xf3b0,r13
09af06  mov r13,#0x120
09af0a  or 0xf3b0,r13
09af0e  jmpr cc_UC,0x09af20
09af10  LAB_09af10: mov r12,#0xff9f
09af14  and 0xf3b0,r12
09af18  mov r12,#0x100
09af1c  or 0xf3b0,r12
09af20  LAB_09af20: mov r12,0xf3b0
09af24  jnb r12.0x2,0x09af9a
09af28  mov r13,#0xffe0
09af2c  and 0xf3b0,r13
09af30  mov r12,0x3ee8
09af34  mov r13,0x3eea
09af38  sub r12,#0xffff
09af3c  subc r13,#0xffff
09af40  jmpr cc_EQ,0x09af8c
09af42  mov r12,0x3efe
09af46  cmp r12,#0xffff
09af4a  jmpr cc_EQ,0x09af84
09af4c  mov r13,0x3ee4
09af50  mov r14,0x3ee6
09af54  mov 0xc190,r13
09af58  mov 0xc192,r14
09af5c  mov r15,0x8464
09af60  mov r1,0x8466
09af64  exts r1, #0x1
09af66  movb RL2,[r15]
09af68  movbz r2,RL2
09af6a  add r15,#0x1
09af6c  addc r1,#0x0
09af6e  exts r1, #0x1
09af70  movb RL1,[r15]
09af72  movbz r15,RL1
09af74  shl r15,#0x8
09af76  add r2,r15
09af78  mov 0xc186,r2
09af7c  mov r15,#0x2
09af7e  or 0xf3b0,r15
09af82  jmpr cc_UC,0x09af94
09af84  LAB_09af84: mov r12,#0x8
09af86  or 0xf3b0,r12
09af8a  jmpr cc_UC,0x09af94
09af8c  LAB_09af8c: mov r12,#0x18
09af90  or 0xf3b0,r12
09af94  LAB_09af94: movb 0xc19c,0xff1c
09af98  rets
09af9a  LAB_09af9a: mov r12,0xf3b0
09af9e  jnb r12.0x1,0x09b030
09afa2  movbz r13,0xc19c
09afa6  shl r13,#0x3
09afa8  mov r14,[r13+#0x3ee8]
09afac  mov r15,[r13+#0x3eea]
09afb0  sub r14,0xc190
09afb4  subc r15,0xc192
09afb8  mov r12,r14
09afba  cmp r12,#0xa
09afbe  jmpr cc_ULE,0x09afd0
09afc0  mov r12,#0xc190
09afc4  mov r13,#0xc186
09afc8  mov r14,#0xa
09afca  calls 0x09b032
09afce  rets
09afd0  LAB_09afd0: mov r13,r12
09afd2  mov r12,#0xc190
09afd6  mov r14,r13
09afd8  mov r13,#0xc186
09afdc  add r14,#0x1
09afde  calls 0x09b032
09afe2  subb 0xc19c,0xff1e
09afe6  movb RL1,0xc19c
09afea  movb RL2,0x3ee2
09afee  cmpb RL1,RL2
09aff0  jmpr cc_NC,0x09b008
09aff2  movbz r12,RL1
09aff4  shl r12,#0x3
09aff6  mov r13,[r12+#0x3ee4]
09affa  mov r14,[r12+#0x3ee6]
09affe  mov 0xc190,r13
09b002  mov 0xc192,r14
09b006  rets
09b008  LAB_09b008: mov r12,0xc186
09b00c  cmp r12,0x3ee0
09b010  jmpr cc_NE,0x09b022
09b012  mov r13,#0xfffd
09b016  and 0xf3b0,r13
09b01a  mov r13,#0x9
09b01c  or 0xf3b0,r13
09b020  rets
09b022  LAB_09b022: mov r12,#0xfffc
09b026  and 0xf3b0,r12
09b02a  mov r12,#0x8
09b02c  or 0xf3b0,r12
09b030  LAB_09b030: rets
*/
