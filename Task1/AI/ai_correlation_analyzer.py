
from groq import Groq
from dotenv import load_dotenv
import os

# Load environment variables
load_dotenv()

api_key = os.getenv("GROQ_API_KEY")

client = Groq(api_key=api_key)

# Replay log path
log_file = r"C:\Users\Ashle\OneDrive\Desktop\03_LR_Advanced_AH\Task1\Logs\replay_log.txt"

# Read replay log
with open(log_file, "r", encoding="utf-8", errors="ignore") as f:
    lines = f.readlines()

# Filter only useful lines
important_keywords = [
    "Error",
    "error",
    "failed",
    "Failed",
    "Warning",
    "warning",
    "500",
    "404",
    "Session",
    "JSESSIONID",
    "cookie",
    "correlation",
    "not found",
    "timeout",
    "web_reg_save_param"
]

filtered_lines = []

for line in lines:
    if any(keyword in line for keyword in important_keywords):
        filtered_lines.append(line.strip())

# Limit log size
optimized_log = "\n".join(filtered_lines[:150])

# Debug print
print("\n===== FILTERED LOG =====\n")
print(optimized_log)

prompt = f"""
You are a Senior LoadRunner Correlation Expert.

Analyze this LoadRunner replay failure log.

Tasks:
1. Identify replay failure reason
2. Identify dynamic values
3. Suggest correlation candidates
4. Suggest LB and RB boundaries
5. Generate web_reg_save_param() code
6. Explain replay failure clearly
7. Suggest replay fix

Replay Log:
{optimized_log}
"""

response = client.chat.completions.create(
    model="llama-3.3-70b-versatile",
    messages=[
        {
            "role": "user",
            "content": prompt
        }
    ],
    temperature=0.2,
    max_tokens=1200
)

result = response.choices[0].message.content

print("\n===== AI ANALYSIS =====\n")
print(result)

# Save report
output_file = r"C:\Users\Ashle\OneDrive\Desktop\03_LR_Advanced_AH\Task1\Reports\ai_correlation_report.txt"

with open(output_file, "w", encoding="utf-8") as f:
    f.write(result)

print("\nAI report generated successfully.")

