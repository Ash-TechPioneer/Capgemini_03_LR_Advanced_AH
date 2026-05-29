from groq import Groq
from dotenv import load_dotenv
import os

# Load environment variables
load_dotenv()

api_key = os.getenv("GROQ_API_KEY")

client = Groq(api_key=api_key)

# Read performance metrics
input_file = r"C:\Users\Ashle\OneDrive\Desktop\03_LR_Advanced_AH\Task10\Inputs\performance_metrics.txt"

with open(input_file, "r", encoding="utf-8") as f:
    metrics = f.read()

prompt = f"""
You are a Senior Performance Architect,
SRE Consultant,
and AI Performance Optimization Expert.

Analyze the following application performance observations.

Generate:
1. Root Cause Analysis
2. JVM Tuning Recommendations
3. Database Optimization Suggestions
4. Thread Pool Tuning Recommendations
5. Connection Pool Optimization
6. Scaling Recommendations
7. Resilience Improvements
8. Recovery Optimization Suggestions
9. Performance Engineering Best Practices
10. Final Optimization Strategy

Provide enterprise-grade recommendations
suitable for performance engineering teams.

Performance Metrics:
{metrics}
"""

response = client.chat.completions.create(
    model="llama-3.3-70b-versatile",
    messages=[
        {
            "role": "user",
            "content": prompt
        }
    ],
    temperature=0.3,
    max_tokens=2200
)

result = response.choices[0].message.content

print("\n===== AI PERFORMANCE TUNING REPORT =====\n")
print(result)

# Save report
output_file = r"C:\Users\Ashle\OneDrive\Desktop\03_LR_Advanced_AH\Task10\Reports\ai_tuning_report.txt"

with open(output_file, "w", encoding="utf-8") as f:
    f.write(result)

print("\nAI tuning report generated successfully.")
