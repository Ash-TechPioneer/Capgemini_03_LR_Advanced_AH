from groq import Groq
from dotenv import load_dotenv
import os

load_dotenv()
api_key = os.getenv("GROQ_API_KEY")
client = Groq(api_key=api_key)

input_file = r"C:\Users\Ashle\OneDrive\Desktop\03_LR_Advanced_AH\Task9\Inputs\performance_observations.txt"

with open(input_file, "r", encoding="utf-8") as f:
    observations = f.read()

prompt = f"""
Generate report in professional consulting style.
You are a Senior Performance Engineer, SRE Expert,
and Executive Performance Consultant.
It should be in detailed format
Analyze the following performance test observations.
Generate:
1. Executive Summary
2. Performance Findings
3. Bottleneck Analysis
4. SLA Compliance Analysis
5. Chaos Engineering Insights
6. Stability Assessment
7. Risk Areas
8. Recommendations
9. Final Conclusion
Keep the report professional and suitable
for management presentation.
Performance Observations:
{observations}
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
    max_tokens=2000
)
result = response.choices[0].message.content
print("\n===== AI EXECUTIVE SUMMARY =====\n")
print(result)
output_file = r"C:\Users\Ashle\OneDrive\Desktop\03_LR_Advanced_AH\Task9\Reports\executive_summary_report.txt"

with open(output_file, "w", encoding="utf-8") as f:
    f.write(result)
print("\nExecutive summary report generated successfully.")
