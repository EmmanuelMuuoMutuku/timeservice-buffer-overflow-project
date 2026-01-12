# Timeservice Buffer Overflow - Educational Security Project
- This repository documents a controlled educational project exploring how buffer overflows occur in C programs, how attackers exploit them, and which modern defenses exist to prevent such attacks.
 
## ⚠️ Educational Use Only  
 - This project was conducted in a controlled lab environment.
 - No production systems were harmed or targeted.


### Project Objectives
 - Demonstrate how unsafe memory handling can lead to control-flow hijacking
 - Redirect program execution into attacker-controlled memory
 - Deliver the exploit in a single UDP packet.
 - Establish a stable remote command execution channel
 	
### Execution Steps:
 1. Vulnerability Analysis & Offset Discovery

#### Length-Check Bypass:
 - The timeservice uses a fixed-size buffer to store user input.
 
##### Problem:
 - While it performs a length check using strlen(), it copies data using memcpy()
 
##### Implementation: 
 - We prefix the payload with a null-byte injection.
 - The "Why": strlen() calculates length by looking for the first null terminator (\x00). By placing it at the second byte, we trick the validation logic into seeing a length of 1 byte, while the memcpy() copies our entire malicious payload into the undersized fixed-size buffer
 
### II. Second Checkpoint: Determining the Offset
 - To control the program flow, we must know exactly how many bytes are required to reach Saved EIP.
 - Implementation: Using a "ruler" payload, we observe the crash in GDB.
 - Observation: The EIP register was overwritten by the bytes at <OFFSET>
 - The "Why" (ASLR Bypass): We used setarch -R via GDB to disable Address Space Layout Randomization (ASLR), ensuring stack address remained constant during our local debugging phase.

  #### Methodology:
 a) Compiled timeservice.c into a debuggable binary: timeservice)
 b) Started the debugger with set follow-fork-mode child to ensure we track the process handling the data.
 c) Put the server into a listening state 
 d) The Ruler Payload to identify the offset
 e) Find the EIP held at <RETURN_ADDRESS>
 f) Examine the stack to find the start of our <STACK_LANDING_ZONE>
 
 
 
### 2. Exploit Development & Shellcode Crafting
 - Execution Steps:
 - Stage 1 (Proof of Concept): use a simple payload to prove we could control the process termination.
 
 #### Methodology for stage 1:
 a) Start the debugger and put the server into a listening state
 b) Assemble the code into raw opcodes (no ELF/section headers)
 c) Extract shellcode bytes
 d) Exploit payload sent via UDP.
 
 - Stage 2 (The shell): Implement a standard /bin/sh shellcode to spawn an interactive shell on the server.
	
 ### 3. Remote Exploitation & Flag Extraction

 #### Main Objective:
 - Start the attack locally on my environment and then move it to the remote Time server.
 
 #### Methodology for Local Validation:
 - Compile the assembly file
 - Create the objdump
 - Refine the hex values by removing addresses, labels, and noise (banners, metadata, headers etc):
 - Start the listener
 - Prepare the C Launcher
 - Run the launcher
 
 
 ### I). Observation: The "Blind Shell" Challenge
 - Upon triggering the overflow on the remote server, I successfully spawned a shell. However, because the connection is via UDP, the shell is "blind" (output is not automatically sent back to us).

 ### II) Solution - Pivoted to Stable TCP Reverse Shell
 
 
 ### III) Key Security Takeaways
 - Input validation must be consistent with memory operations
 - Unsafe C functions can undermine otherwise well-intentioned checks
 - Modern defenses (ASLR, stack canaries, NX, PIE) significantly raise the bar but must be correctly configured
 - Secure software design starts with memory-safe programming practices
