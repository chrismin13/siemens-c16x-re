// inj_trap67_resched @ 09eafa  (90 bytes)

/* WARNING: Control flow encountered bad instruction data */
/* WARNING: Switch with 1 destination removed at 0x09eb16 : 256 cases all go to same destination */
/* WARNING: Switch with 1 destination removed at 0x09ec88 : 256 cases all go to same destination */
/* WARNING: Switch with 1 destination removed at 0x09edfa : 256 cases all go to same destination */
/* WARNING: Switch with 1 destination removed at 0x09ef6a : 256 cases all go to same destination */
/* Brings the four injectors up to date after the fuel amount or angle was recalculated. For each
   injector not cut by CD26 it jumps through table 0x9360A by the injector's state: still waiting =
   new start tooth; injector open = the running pulse is lengthened or shortened to the new amount
   (09ebd2); already closed and the amount grew by more than 0xF6AE = one short make-up pulse
   (09ec30, FDEC bit cleared). Software trap 0x67, issued by fuel_inj_quantity_calc 0d6346 */

void inj_trap67_resched(void)

{
  __atomic(1);
  PSW = PSW & 0xfff | 0x7000;
  if (((((v_inj_disable_mask & 1) != 0) && ((v_inj_disable_mask & 2) != 0)) &&
      ((v_inj_disable_mask & 4) != 0)) && ((v_inj_disable_mask & 8) != 0)) {
    return;
  }
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


/* ---- disassembly ----
09eafa  scxt 0xfe10,#0xf2f2
09eafe  atomic #0x1
09eb00  bfldh 0xff10,#0xf0,#0x70
09eb04  nop
09eb06  movb RL0,0xcd26
09eb0a  andb RL0,#0x1
09eb0c  jmpa cc_NE,0x09ec78
09eb10  movbz r0,RL3
09eb12  mov r0,[r0+#0xb60a]
09eb16  jmpi cc_UC,[r0]
09ec78  LAB_09ec78: movb RL0,0xcd26
09ec7c  andb RL0,#0x2
09ec7e  jmpa cc_NE,0x09edea
09ec82  movbz r0,RH3
09ec84  mov r0,[r0+#0xb61e]
09ec88  jmpi cc_UC,[r0]
09edea  LAB_09edea: movb RL0,0xcd26
09edee  andb RL0,#0x4
09edf0  jmpa cc_NE,0x09ef58
09edf4  movbz r0,RL4
09edf6  mov r0,[r0+#0xb632]
09edfa  jmpi cc_UC,[r0]
09ef58  LAB_09ef58: movb RL0,0xcd26
09ef5c  andb RL0,#0x8
09ef60  jmpa cc_NE,0x09f0cc
09ef64  movbz r0,RH4
09ef66  mov r0,[r0+#0xb646]
09ef6a  jmpi cc_UC,[r0]
09f0cc  LAB_09f0cc: pop 0xfe10
09f0ce  reti
*/
