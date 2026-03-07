from docx import Document

# Create a new Document
doc = Document()

# Title
doc.add_heading('Complete GPSC Preparation Guide for College Students', level=1)

# Introduction
doc.add_paragraph("This document provides a step-by-step guide on how to prepare for the Gujarat Public Service "
                  "Commission (GPSC) exam while managing college studies. If you start early and follow this strategy, "
                  "you can crack GPSC right after graduation.")

# Exam Pattern
doc.add_heading('📌 GPSC Exam Pattern & Stages', level=2)
doc.add_paragraph("GPSC consists of three stages:")
doc.add_paragraph("1. **Prelims (Objective MCQs)**\n"
                  "   - Paper 1: General Studies (200 Marks, 3 Hours)\n"
                  "   - Paper 2: CSAT (200 Marks, 3 Hours)\n"
                  "2. **Mains (Descriptive - 900 Marks)**\n"
                  "   - Gujarati Language (150 Marks)\n"
                  "   - English Language (150 Marks)\n"
                  "   - Essay (150 Marks)\n"
                  "   - General Studies 1: History & Culture (150 Marks)\n"
                  "   - General Studies 2: Polity & Governance (150 Marks)\n"
                  "   - General Studies 3: Economy, Science, Environment (150 Marks)\n"
                  "3. **Interview (100 Marks)**")

# Step-by-Step Strategy
doc.add_heading('📌 Step-by-Step Strategy for GPSC Preparation', level=2)

# Phase 1: Foundation
doc.add_heading('🔹 Phase 1: Build a Strong Foundation (3rd Year)', level=3)
doc.add_paragraph("✅ **Step 1: Understand the Exam Pattern & Syllabus**\n"
                  "- Download the official GPSC syllabus from [https://gpsc.gujarat.gov.in](https://gpsc.gujarat.gov.in)"
                  "\n- Analyze previous year question papers (PYQs).")

doc.add_paragraph("✅ **Step 2: Read NCERTs for Basic Knowledge (3-4 Months)**\n"
                  "- **Polity:** NCERT Class 9-12 + M. Laxmikanth\n"
                  "- **History:** NCERT Class 6-12 + Gujarat History Books\n"
                  "- **Geography:** NCERT Class 6-12 + Gujarat Geography\n"
                  "- **Economy:** NCERT Class 11-12 + Ramesh Singh\n"
                  "- **Science & Tech:** NCERT Class 6-10 basics + Current Affairs\n"
                  "- **Gujarat GK:** Gujarat Government websites + Local Newspapers")

doc.add_paragraph("✅ **Step 3: Start Reading Newspapers Daily (30 Min)**\n"
                  "- Gujarat Samachar / Sandesh (For Gujarat Affairs)\n"
                  "- The Hindu / Indian Express (For National & International Affairs)")

# Phase 2: Standard Books
doc.add_heading('🔹 Phase 2: Advanced Books & Deep Study (Final Year)', level=3)
doc.add_paragraph("📖 **Best Books for GPSC:**\n"
                  "- **History & Culture:** Gujarat Ni Asmita (KP Pandya), Spectrum (Modern India)\n"
                  "- **Polity:** M. Laxmikanth, Gujarat Rajyavyavastha\n"
                  "- **Economy:** Gujarat Economy (KP Pandya), Ramesh Singh\n"
                  "- **Geography:** GC Leong + Gujarat Geography Book\n"
                  "- **Science & Tech:** NCERT Science Books (6-10) + Current Affairs")

# Phase 3: Answer Writing & Prelims Practice
doc.add_heading('🔹 Phase 3: Prelims Practice & Answer Writing (Before Exam)', level=3)
doc.add_paragraph("✅ **1. Prelims MCQ Practice (Daily 50-100 Questions)**\n"
                  "- Buy **Lucent GK or GPSC Prelims Question Bank**\n"
                  "- Join **Online MCQ Test Series**")

doc.add_paragraph("✅ **2. Mains Answer Writing (Weekly 3-4 Questions)**\n"
                  "- Write 150-250 word answers for GS papers\n"
                  "- Use **Gujarat examples & case studies**")

# Time Management Plan
doc.add_heading('📌 How to Manage GPSC + College Studies?', level=2)
doc.add_paragraph("📅 **Daily Study Routine (3-4 Hours per Day)**\n"
                  "**Morning:**\n"
                  "- 30 min: Newspaper Reading\n"
                  "- 1 hour: NCERTs / Standard Books\n\n"
                  "**Evening:**\n"
                  "- 1-2 hours: Prelims MCQs or Mains Writing\n\n"
                  "**Weekend:**\n"
                  "- Mock Tests (Prelims + Mains)\n"
                  "- Gujarat GK & Optional Subject Study\n"
                  "- Revision & Notes Making")

# Best Online Resources
doc.add_heading('📌 Best Online Resources for GPSC Preparation', level=2)
doc.add_paragraph("🔹 **YouTube Channels:**\n"
                  "- Liberty Career Academy\n"
                  "- Unacademy GPSC\n"
                  "- Maru Gujarat GPSC\n\n"
                  "🔹 **Websites & Telegram Channels:**\n"
                  "- GPSC Official Website: [https://gpsc.gujarat.gov.in](https://gpsc.gujarat.gov.in)\n"
                  "- Vision IAS / Insights IAS\n"
                  "- Gujarat Government Websites")

# First Attempt Strategy
doc.add_heading('📌 When Should You Attempt GPSC First?', level=2)
doc.add_paragraph("✅ **Ideal First Attempt:** Right After Graduation (2026-27)\n"
                  "- Gives you **1.5-2 years of solid preparation**.\n"
                  "- If needed, **you can attempt again in 2027-28**.")

# Final Tips
doc.add_heading('📌 Bonus Tips for GPSC Success', level=2)
doc.add_paragraph("✅ **Consistency Matters** – Even **3-4 hours daily** can help you crack GPSC.\n"
                  "✅ **Avoid Too Many Sources** – Stick to **limited books & revise them**.\n"
                  "✅ **Practice Answer Writing** – This is **VERY important for Mains**.\n"
                  "✅ **Stay Updated on Gujarat Current Affairs** – Read **state budget & reports**.\n"
                  "✅ **Take Mock Tests Seriously** – It will **boost your Prelims & Mains scores**.")

# Final Motivation
doc.add_heading('🚀 Conclusion: You Can Crack GPSC While in College!', level=2)
doc.add_paragraph("- You are in **3rd-year engineering**, so **you have enough time**.\n"
                  "- Start **slowly** with NCERTs, newspapers, and standard books.\n"
                  "- By final year, **increase answer writing & MCQ practice**.\n"
                  "- After graduation, **go full-time for GPSC preparation**.")

# Save the document
file_path = "GPSC_Preparation_Guide.docx"
doc.save(file_path)


