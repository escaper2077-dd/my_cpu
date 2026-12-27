#include <riscv.h>
#include <common.h> //types.h
#include <defs.h>
#include <npc.h>

extern TOP_NAME dut;  		

#include <types.h>
u64 sim_clk_count   = 0;
u64 sim_instr_count = 0;
u64 sim_time        = 0;

u64  get_sim_clk_count()      {  return sim_clk_count;    }
void update_sim_clk_count()   {         sim_clk_count++;  } 
void update_instr_count()     {         sim_instr_count++;}

void check_ebreak(const commit_t *commit) {
    if (commit->instr == inst_ebreak) {
        /* AM halt(code) 是 mv a0, code; ebreak。成功标准是 a0==0，不能把任意 ebreak 当 PASS。 */
        uint32_t a0 = (uint32_t)gpr(10);
        if (a0 == 0) {
            sim_exit("HIT GOOD TRAP", 0);
        } else {
            char buf[80];
            snprintf(buf, sizeof(buf), "HIT BAD TRAP a0=%u", a0);
            sim_exit(buf, 1);
        }
    }
}
void get_commit_info(commit_t * commit){
    commit->pc         = dut.commit_pc;
    commit->next_pc    = dut.commit_next_pc;
    commit->instr      = dut.commit_instr;
    commit->mem_addr   = dut.commit_mem_addr;
    commit->mem_rdata  = dut.commit_mem_rdata;
    commit->mem_wdata  = dut.commit_mem_wdata;
}
void get_cpu_info(CPU_state * diff_cpu){
  diff_cpu->pc= cpu.pc;
  memcpy(diff_cpu->gpr, cpu.gpr, sizeof(diff_cpu->gpr));
  memcpy(diff_cpu->csr, cpu.csr, sizeof(diff_cpu->csr));
}
bool check_inst_trigger(){
  return sim_instr_count >= CONFIG_INSTR_TRACE_START;
}

void execute(uint64_t n){
  for (   ;n > 0; n --) {
    commit_t commit = {0};
    while(dut.commit != 1){      
      npc_single_cycle();
    }
    get_commit_info(&commit);
    check_ebreak(&commit);
    npc_single_cycle();                  
    update_cpu_state();    
    sim_instr_count++;
    IFDEF(CONFIG_TRACE,     if(check_inst_trigger()) instr_trace_dispatch(commit.pc, commit.instr, sim_instr_count));
    IFDEF(CONFIG_DIFFTEST,  difftest_step(&commit));      
  }
}

//timer
u64 timer_start = 0;
u64 timer_end   = 0;

void cpu_exec(uint64_t n) {
  timer_start = get_time();
  execute(n); 
}


