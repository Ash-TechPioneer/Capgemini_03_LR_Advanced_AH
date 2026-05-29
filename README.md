# AI-Enabled Performance Engineering and Chaos Testing Framework

> **Candidate:** Ashlesha Vijay Hedaoo | **Superset ID:** 6375870
> **Date of Execution:** 28 May 2026
> **Application Under Test:** JPetStore (localhost:8080)

---

## Table of Contents

- [Project Overview](#project-overview)
- [Tech Stack](#tech-stack)
- [Project Structure](#project-structure)
- [Prerequisites](#prerequisites)
- [Environment Setup](#environment-setup)
- [Task Execution Guide](#task-execution-guide)
  - [Task 1 – AI-Powered Auto-Correlation](#task-1--ai-powered-auto-correlation)
  - [Task 2 – AI-Driven Script Hardening](#task-2--ai-driven-script-hardening)
  - [Task 5 – SRE (SLO) Auto-Termination on SLA Breach](#task-5--sre-slo-auto-termination-on-sla-breach)
  - [Task 6 – SRE (Chaos) Failover Resilience](#task-6--sre-chaos-failover-resilience)
  - [Task 9 – Agentic Result Summary](#task-9--agentic-result-summary)
  - [Task 10 – Automated Performance Tuning Recommendations](#task-10--automated-performance-tuning-recommendations)
- [Tasks Not Performed](#tasks-not-performed)
- [Key Results Summary](#key-results-summary)
- [AI Model Details](#ai-model-details)
- [Monitoring](#monitoring)
- [Notes](#notes)

---

## Project Overview

This project implements an **AI-Enabled Performance Engineering Framework** for the JPetStore web application. It combines **LoadRunner Professional** for load generation, **Groq AI (llama-3.3-70b-versatile)** for intelligent script analysis and recommendations, and **Dynatrace** for real-time application monitoring.

The framework covers:
- AI-driven script correlation and hardening (no manual coding required)
- SLA-monitored load execution with automatic breach detection
- Chaos engineering via application server termination under live load
- AI-generated executive performance summaries and tuning recommendations

**6 out of 10 tasks were executed.** Tasks 3, 4, 7, and 8 require cloud infrastructure (Cloud Load Generators, Cloud Load Balancer, CloudWatch, AWS Fault Injection) which was not available in this environment.

---

## Tech Stack

| Component | Tool / Version |
|---|---|
| Load Testing Tool | LoadRunner Professional |
| Application Under Test | JPetStore on Apache Tomcat 9.0.113 (port 8080) |
| AI / LLM | Groq API — `llama-3.3-70b-versatile` |
| Monitoring | Dynatrace |
| Language | Python 3.14.4 |
| IDE | VS Code with Claude AI |
| OS | Windows 10 (Version 10.0.26200.8457) |
| Load Generator | localhost only (no cloud LGs) |

---

## Project Structure

```
03_LR_Advanced_AH/
│
├── Task1/                          # AI-Powered Auto-Correlation
│   ├── AI/
│   │   ├── .env                    # Groq API key
│   │   └── ai_correlation_analyzer.py
│   ├── jpetstore/                  # JPetStore Maven project
│   ├── Logs/
│   │   └── replay_log.txt          # Failed replay log fed to AI
│   ├── Reports/
│   │   └── ai_correlation_report.txt
│   ├── Screenshots/
│   └── Scripts/
│
├── Task2/                          # AI-Driven Script Hardening
│   ├── AI/
│   │   └── ai_script_hardening.py
│   ├── Logs/
│   │   └── hardening_replay_log.txt
│   ├── Reports/
│   │   └── ai_hardening_report.txt
│   ├── Screenshots/
│   └── Scripts/
│
├── Task5/                          # SRE SLO – SLA Monitoring
│   └── (LR Scenario + Analysis files)
│
├── Task6/                          # SRE Chaos – Server Termination
│   └── Report_Chaos_engineering.htm
│
├── Task9/                          # Agentic AI Result Summary
│   ├── AI/
│   │   └── ai_executive_summary.py
│   ├── Inputs/
│   │   └── performance_observations.txt
│   ├── Reports/
│   │   └── executive_summary_report.txt
│   └── Screenshot/
│
└── Task10/                         # Automated Tuning Recommendations
    ├── AI/
    │   └── ai_tuning_recommendations.py
    ├── Inputs/
    │   └── performance_metrics.txt
    └── Reports/
        └── ai_tuning_report.txt
```

---

## Prerequisites

- LoadRunner Professional installed (with VuGen and Controller)
- Python 3.14+ installed and added to PATH
- Groq account with an active API key ([console.groq.com](https://console.groq.com))
- Dynatrace agent running and connected to the JPetStore Tomcat process
- Java / Maven installed (for running JPetStore via `mvnw`)
- MySQL running locally with the `jpetstore` database

Install Python dependencies for all tasks:

```bash
pip install groq requests python-dotenv
```

---

## Environment Setup

### 1. Start the JPetStore Application

```bash
cd 03_LR_Advanced_AH\Task1\jpetstore
mvnw tomcat9:run
```

Tomcat 9.0.113 will start on **port 8080**. Confirm access at:
```
http://localhost:8080/jpetstore/actions/Catalog.action
```

### 2. Configure the Groq API Key

Create a `.env` file inside each Task's `AI/` folder:

```
GROQ_API_KEY=gsk_xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx
```

Get your key from [console.groq.com/keys](https://console.groq.com/keys).

### 3. Verify Python Environment

```bash
python --version       # Should show Python 3.14.x
pip install groq requests python-dotenv
```

---

## Task Execution Guide

### Task 1 – AI-Powered Auto-Correlation

**Objective:** Use a GenAI agent to analyze a failed LoadRunner replay log and automatically inject the correct `web_reg_save_param_regexp` correlation code.

**Steps:**

1. Record the LoadRunner script `LR_Advanced_SRE_AI_Cloud` against `http://localhost:8080/jpetstore`
2. Replay the script — it will **fail** with Error -26630 (HTTP 400) due to missing `jsessionid` correlation
3. Copy the replay log to `Task1/Logs/replay_log.txt`
4. Run the AI correlation analyzer:

```bash
cd Task1\AI
python ai_correlation_analyzer.py
```

5. The AI will output the correlation fix and save the report to `Task1/Reports/ai_correlation_report.txt`
6. Apply the AI-generated `web_reg_save_param_regexp` into the LR script Action.c
7. Replay again — the script should now **pass**

**Expected Output:** Script passes replay with no manual correlation coding. Report saved to `Task1/Reports/ai_correlation_report.txt`.

**AI Prompt Structure in Script:**
```
1. Identify all dynamic values in the log
2. Identify the correlation pattern (LB/RB or RegExp)
3. Generate web_reg_save_param code
4. Explain the replay failure
5. Suggest the replay fix
```

---

### Task 2 – AI-Driven Script Hardening

**Objective:** Pass the recorded LR C-code to an LLM to inject dynamic error handling and response validation checks for every transaction.

**Steps:**

1. Create the Task2 folder structure:

```bash
cd 03_LR_Advanced_AH\Task2
mkdir AI Logs Scripts Screenshots Reports
```

2. Stop the JPetStore server (Ctrl-C on the mvnw process)
3. Replay the LR script while the server is **down** to generate a hardening log with real errors:
   - Error -27792: Connection Refused
   - Warning -26626: HTTP 404 on favicon.ico
4. Copy the failed replay log to `Task2/Logs/hardening_replay_log.txt`
5. Run the AI hardening script:

```bash
cd Task2\AI
python ai_script_hardening.py
```

6. The AI will generate a hardened version of the LR C-code with injected `lr_error_message` calls, retry logic, and session validation
7. Report saved to `Task2/Reports/ai_hardening_report.txt`

**AI-Injected Hardening Elements:**
- Connection retry loop with `MAX_RETRIES` and `RETRY_DELAY`
- `lr_error_message("Failed to connect to server %s:%d (HTTP Status Code: %d)")` for HTTP failures
- `if (web_get_int_property("http.session_id") == 0)` session validation
- `lr_output_message` for successful connection, mid-script validation, and cleanup in `end()`

---

### Task 5 – SRE (SLO) Auto-Termination on SLA Breach

**Objective:** Run a load test with SLA rules configured in the LoadRunner Controller. The Controller should detect SLA breaches and log them in the Analysis report.

**Steps:**

1. Open **LoadRunner Controller** and create a new Manual Scenario
2. Add script: `LR_Advanced_SRE_AI_Cloud` | Quantity: 50 | Load Generator: localhost
3. Configure the Global Schedule:
   ```
   Initialize: 50 Vusers every 00:00:15
   Start Vusers: 5 every 00:00:01
   Duration: Run for 00:10:00
   Stop Vusers: 5 every 00:00:01
   ```
4. In the **Service Level Agreement** panel, add SLA rules:
   - Transaction Response Time (Percentile) — set goal of 2 seconds for T01, T02, T03, T05
   - Average Throughput (bytes/second)
5. Run the scenario
6. After completion, open **LoadRunner Analysis** and open the `.lra` file
7. View the Summary Report — SLA Status column will show Pass/Fail per transaction

**SLA Results (from execution):**

| Transaction | SLA Goal (s) | Avg (s) | Status | Violation % |
|---|---|---|---|---|
| T01_Login | 2 | 0.722 | FAIL | 17.35% |
| T02_Search | 2 | 2.278 | FAIL | 104.5% |
| T03_AddToCart | 2 | 2.529 | FAIL | 111.6% |
| T04_Checkout | — | 9.672 | No SLA | — |
| T05_SignOut | 2 | 0.846 | PASS | 0% |

Total: **352 Passed, 32 Failed**

---

### Task 6 – SRE (Chaos) Failover Resilience

**Objective:** Terminate the application server during active load to simulate a chaos event. Observe TPS drop and recovery in LoadRunner Analysis and Dynatrace.

**Steps:**

1. Open **LoadRunner Controller** → Create Scenario4:
   - Script: `LR_Advanced_SRE_AI_Cloud` | 50 Vusers | localhost
   - Schedule: Initialize 50 every 00:00:01, Start 5 every 00:00:01, Run 00:10:00
2. Run the scenario and wait for all 50 Vusers to reach running state
3. At approximately the **3-minute mark**, terminate the JPetStore server:
   ```
   Press Ctrl-C in the mvnw terminal → Y to confirm
   ```
4. Observe errors in the Controller: Error -27792 (Connection Refused) will flood the output
5. After approximately 30 seconds, restart the server:
   ```bash
   mvnw tomcat9:run
   ```
6. Let the scenario complete (5–6 minutes total)
7. Open LoadRunner Analysis → Open the `.lra` file → View `Report_Chaos_engineering.htm`

**Chaos Test Results (from execution):**

| Metric | Value |
|---|---|
| Scenario Duration | 5 minutes 52 seconds |
| Maximum Running Vusers | 50 |
| Total Hits | 1,653 |
| Avg Hits/Second | 4.683 |
| Peak Hits/Second (recovery spike) | 100 |
| Avg Throughput | 41,659.983 bytes/s |
| Peak Throughput (recovery) | 8,49,724 bytes/s |
| Total Passed Transactions | 253 |
| Total Failed Transactions | 4,223 |
| Passed Transactions Ratio | 5.652% |

**HTTP Response Codes During Chaos:**

| Code | Count |
|---|---|
| HTTP 200 | 1,453 |
| HTTP 302 | 101 |
| HTTP 404 | 50 |
| HTTP 500 | 49 |

**Dynatrace Observations:**
- Response time: spiked to ~2.6s during outage
- Failure rate: peaked at ~8% during chaos window
- HTTP errors: peaked at ~15/min
- Throughput: dropped to near zero during outage, recovered post-restart

---

### Task 9 – Agentic Result Summary

**Objective:** Feed performance observations to a Groq AI agent to generate a structured Executive Performance Summary report.

**Steps:**

1. Prepare `Task9/Inputs/performance_observations.txt` with the test summary, SLA conditions, chaos results, and observations
2. Run the AI executive summary script:

```bash
cd Task9\AI
python ai_executive_summary.py
```

3. Report is saved to `Task9/Reports/executive_summary_report.txt`

**AI Report Sections Generated:**
1. Executive Summary
2. Performance Findings
3. Bottleneck Analysis — **T04_Checkout identified as primary bottleneck**
4. SLA Compliance
5. Chaos Engineering Insights
6. Stability Assessment
7. Risk Areas
8. Recommendations and Final Conclusion

---

### Task 10 – Automated Performance Tuning Recommendations

**Objective:** Feed the Analysis report metrics and server logs to an LLM to generate concrete, actionable performance tuning recommendations.

**Steps:**

1. Prepare `Task10/Inputs/performance_metrics.txt` with performance metrics from the LR Analysis report
2. Run the AI tuning recommendations script:

```bash
cd Task10\AI
python ai_tuning_recommendations.py
```

3. Report saved to `Task10/Reports/ai_tuning_report.txt`

**AI-Generated Recommendations (from execution):**

**JVM Tuning:**
```
-Xmx16g -Xms16g -XX:NewRatio=2 -XX:SurvivorRatio=6
-XX:MaxTenuringThreshold=15 -XX:+UseG1GC
```

**Database Optimization:**
```
spring.datasource.url=jdbc:mysql://localhost:3306/jpetstore
# Increase connection pool size
# Implement indexing on high-query columns
```

**Circuit Breaker (Resilience):**
```
spring.cloud.circuitbreaker.enabled=true
spring.cloud.circuitbreaker.timeout=5000
spring.cloud.circuitbreaker.retry.max-attempts=3
```

**Recovery Optimization:**
```
spring.cloud.recovery.enabled=true
spring.cloud.recovery.timeout=30000
spring.cloud.recovery.retry.max-attempts=2
```

---

## Tasks Not Performed

The following tasks were not executed due to the absence of cloud infrastructure:

| Task | Requirement | Reason Not Performed |
|---|---|---|
| Task 3 – Global Cloud Distribution | Cloud Load Generators across 3 geographic regions | No cloud LGs available; only localhost used |
| Task 4 – Burst Load Validation | Cloud Load Balancer, 200 Vusers | No Cloud LB available; local max 50 Vusers |
| Task 7 – Horizontal Auto-Scaling | CloudWatch metrics, Scale-Out at 70% CPU | No CloudWatch or auto-scaling policy configured |
| Task 8 – Elasticity Stress Test | Cloud Scale-In / de-provisioning logic | No cloud infrastructure for elasticity testing |

---

## Key Results Summary

| Task | Result | Key Metric |
|---|---|---|
| Task 1 – Auto-Correlation | PASS | Script failed (3 errors) → AI injected correlation → Script passed (2.669s) |
| Task 2 – Script Hardening | PASS | AI injected retry logic + lr_error_message for HTTP 400/404/500 and connection refused |
| Task 3 – Cloud Distribution | NOT PERFORMED | — |
| Task 4 – Burst Load | NOT PERFORMED | — |
| Task 5 – SLA Monitoring | PASS | SLA breaches detected: T02_Search 104.5%, T03_AddToCart 111.6% |
| Task 6 – Chaos Engineering | PASS | Server terminated at 3-min mark; 4,223 failed txns; recovery spike to 100 hits/s |
| Task 7 – Auto-Scaling | NOT PERFORMED | — |
| Task 8 – Elasticity Test | NOT PERFORMED | — |
| Task 9 – AI Summary | PASS | Executive report generated; T04_Checkout identified as primary bottleneck |
| Task 10 – AI Recommendations | PASS | 9-section tuning report with JVM, DB, circuit breaker, and recovery configs |

---

## AI Model Details

| Property | Value |
|---|---|
| Provider | Groq |
| Model | `llama-3.3-70b-versatile` |
| Temperature | 0.2 (correlation/hardening) |
| API Key Name | `Lr_Advanced_AH` |
| Key Created | 28-05-2026 |
| Expiration | Never |

All AI scripts follow this pattern:

```python
from groq import Groq
from dotenv import load_dotenv
import os

load_dotenv()
client = Groq(api_key=os.getenv("GROQ_API_KEY"))

response = client.chat.completions.create(
    model="llama-3.3-70b-versatile",
    messages=[{"role": "user", "content": prompt}],
    temperature=0.2
)

result = response.choices[0].message.content
```

---

## Monitoring

**Dynatrace** was connected to the local Tomcat process throughout Task 5 and Task 6 execution.

Key metrics monitored:
- `JPetStore (/jpetstore)` service — Response time, Failure rate, Throughput, HTTP errors
- `tomcat*x` process — CPU usage, Memory used (MB), GC collection count, GC collection time, Network traffic

**Dynatrace Tenant:** `vut40658.apps.dynatrace.com`

During the chaos test (Task 6), Dynatrace captured:
- Failure rate spike to ~8% during server outage
- HTTP error rate spike to ~15/min
- Memory rose from ~300 MB to ~400 MB under load, then dropped on restart

---

## Notes

- All load tests used **localhost** as the only Load Generator — no cloud distribution was performed.
- The LR script name used throughout is `LR_Advanced_SRE_AI_Cloud` (Multi Protocol, Web - HTTP/HTML).
- The JPetStore script covers 5 transactions: `T01_Login`, `T02_Search`, `T03_AddToCart`, `T04_Checkout`, `T05_SignOut`.
- `T04_Checkout` consistently showed the **highest response time** across all test runs (avg 9.672s in SLA test, 7.612s in chaos test) and is identified as the **primary performance bottleneck**.
- AI report files are plain text (`.txt`) and can be opened in any text editor or VS Code.
- The `.env` file containing the Groq API key should **never** be committed to version control. Add it to `.gitignore`.

```
# .gitignore
Task1/AI/.env
Task2/AI/.env
Task9/AI/.env
Task10/AI/.env
```
