from groq import Groq
from dotenv import load_dotenv
import os

# Load API key
load_dotenv()

api_key = os.getenv("GROQ_API_KEY")

client = Groq(api_key=api_key)

# Read replay log
log_file = r"C:\Users\Ashle\OneDrive\Desktop\03_LR_Advanced_AH\Task2\Logs\hardening_replay_log.txt"

with open(log_file, "r", encoding="utf-8", errors="ignore") as f:
    lines = f.readlines()

# Filter important lines
keywords = [
    "404",
    "500",
    "timeout",
    "failed",
    "Error",
    "refused",
    "unavailable",
    "not found",
    "connection",
    "Session"
]

filtered = []

for line in lines:
    if any(word.lower() in line.lower() for word in keywords):
        filtered.append(line.strip())

optimized_log = "\n".join(filtered[:150])

print("\n===== FILTERED LOG =====\n")
print(optimized_log)

prompt = f"""
You are a Senior LoadRunner Performance Engineer and SRE Expert.

Analyze this LoadRunner replay failure log.

Generate hardened LoadRunner C code with:

1. lr_error_message()
2. lr_output_message()
3. web_reg_find()
4. Conditional validation logic
5. HTTP status validation
6. Session validation
7. Retry recommendations
8. Replay diagnostics
9. Failure explanation

Replay Log:
{optimized_log}

Generate production-style hardened LoadRunner code.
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
    max_tokens=1800
)

result = response.choices[0].message.content

print("\n===== AI HARDENING ANALYSIS =====\n")
print(result)

# Save report
output_file = r"C:\Users\Ashle\OneDrive\Desktop\03_LR_Advanced_AH\Task2\Reports\ai_hardening_report.txt"

with open(output_file, "w", encoding="utf-8") as f:
    f.write(result)

print("\nAI hardening report generated successfully.")
