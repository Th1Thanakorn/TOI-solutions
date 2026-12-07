# TOI17 - Sequel

## Problem Summary
กำหนดให้ <img src="images/math/inline_001.svg" alt="N" /> เป็นจำนวนเต็มบวก และให้ <img src="images/math/inline_002.svg" alt="a_1,a_2,\dots,a_N" /> เป็นจำนวนเต็มบวก โดยโจทย์กำหนดว่าจะต้องตอบคำถามจำนวน <img src="images/math/inline_003.svg" alt="Q" /> คำถาม โดยคำถามที่ <img src="images/math/inline_004.svg" alt="i" /> ประกอบด้วยจำนวนเต็มบวกสามจำนวน <img src="images/math/inline_005.svg" alt="L,M,R" /> และจะต้องส่งออก <img src="images/math/inline_006.svg" alt="a_{L+M}+a_{L+2M}+\cdots+a_{L+kM}" /> เมื่อ <img src="images/math/inline_007.svg" alt="k" /> เป็นจำนวนเต็มบวกมากที่สุดซึ่ง <img src="images/math/inline_008.svg" alt="L+kM\leqslant R" />

## Subtask 1-2 (18 คะแนน)
สำหรับชุดทดสอบที่ 1 เราสามารถไล่ตอบคำถามแต่ละคำถามได้โดยการไล่หา <img src="images/math/inline_009.svg" alt="a_{L+M},a_{L+2M},\dots,a_{L+kM}" /> ตามปกติ ซึ่งแต่ละ queries จะต้องคำนวณประมาณ <img src="images/math/inline_010.svg" alt="\tfrac{R-L}{M}\leqslant N" /> ครั้ง ดังนั้นเราสามารถไล่ตอบด้วย time complexity <img src="images/math/inline_011.svg" alt="\mathcal{O}(Q\cdot N)" /> และสำหรับชุดทดสอบที่ 2 เราจะต้องคำนวณเพียง 1 ครั้งต่อ query ซึ่งจะได้ time complexity <img src="images/math/inline_012.svg" alt="\mathcal{O}(Q)" />

## Subtask 3-5 (49 คะแนน)
สำหรับชุดทดสอบเหล่านี้ หากเราคำนวณด้วยวิธีการเช่นเดียวกันกับกรณีด้านบนเราจะใช้ time complexity <img src="images/math/inline_011.svg" alt="\mathcal{O}(Q\cdot N)" /> ซึ่งอาจไม่สามารถผ่าน subtask นี้ได้ แต่เราสามารถใช้ความที่ <img src="images/math/inline_013.svg" alt="M" /> มีค่าน้อยเพื่อนำมาใช้ประโยชน์แทน เพื่อความง่ายจะขอยกตัวอย่างต่อไปนี้
- เมื่อ <img src="images/math/inline_014.svg" alt="M=1" /> เราสังเกตว่าเราสามารถหาผลรวมของ <img src="images/math/inline_015.svg" alt="a_{L+1},a_{L+2},\dots,a_{R}" /> ได้ภายใน <img src="images/math/inline_016.svg" alt="\mathcal{O}(1)" /> ด้วยการใช้ prefix sum <img src="images/math/inline_017.svg" alt="\mathrm{sum}=\mathrm{pref}[R]-\mathrm{pref}[L-1]" />
- เมื่อ <img src="images/math/inline_018.svg" alt="1\leqslant M\leqslant 10" /> เราสามารถหาผลรวมของ <img src="images/math/inline_009.svg" alt="a_{L+M},a_{L+2M},\dots,a_{L+kM}" /> ได้เช่นเดียวกันใน <img src="images/math/inline_016.svg" alt="\mathcal{O}(1)" /> ด้วยการใช้ prefix sum โดยเราอาจจะนิยาม prefix sum แตกต่างจากเคส <img src="images/math/inline_014.svg" alt="M=1" /> ได้โดยการให้ <img src="images/math/inline_019.svg" alt="\mathrm{pref}[M][i][j]" /> เป็นผลรวม <img src="images/math/inline_020.svg" alt="a_{i+M}+a_{i+2M}+\cdots+a_{i+jM}" /> เมื่อ <img src="images/math/inline_021.svg" alt="i=0,1,\dots,M-1" /> เป็นตำแหน่งเริ่ม
เราสังเกตว่าการนิยาม prefix sum ดังกล่าวจะมี space complexity <img src="images/math/inline_022.svg" alt="\mathcal{O}(10N)" /> เพราะว่าแต่ละ <img src="images/math/inline_023.svg" alt="M=1,2,\dots,10" /> จะต้องสร้างช่องรวมทั้งหมดประมาณ <img src="images/math/inline_024.svg" alt="M\cdot \tfrac{N}{M}" /> ช่อง และเราก็สามารถคำนวณ prefix sum ได้ใน <img src="images/math/inline_022.svg" alt="\mathcal{O}(10N)" /> เช่นกัน

## Final Solution
เราสามารถสังเกตได้จาก subtask ว่าถ้าหาก <img src="images/math/inline_013.svg" alt="M" /> มีค่ามากๆ จะเป็นประโยชน์กว่าที่เราจะทำการหาตรงๆ แทนที่จะทำ prefix sum เพราะการทำ prefix sum จะหาได้ด้วย time complexity <img src="images/math/inline_025.svg" alt="\mathcal{O}(N)" /> เสมอวำหรับทุกค่า <img src="images/math/inline_013.svg" alt="M" /> และสังเกตได้ว่าถ้าหาก <img src="images/math/inline_013.svg" alt="M" /> มีค่าน้อยๆ การทำ prefix sum จะเป็นประโยชน์มากกว่าเพราะสามารถตอบคำถามได้ใน <img src="images/math/inline_016.svg" alt="\mathcal{O}(1)" /> นั่นคือสำหรับแต่ละ <img src="images/math/inline_013.svg" alt="M" /> จะได้ตารางเปรียบเทียบดังนี้

| Algorithm | Time Complexity (Build) | Time Complexity (Query) | Space Complexity |
|:---|:---|:---|:---|
| Brute-force | - | <img src="images/math/inline_026.svg" alt="\mathcal{O}\left(\tfrac{N}{M}\right)" /> | <img src="images/math/inline_016.svg" alt="\mathcal{O}(1)" /> |
| Prefix sums | <img src="images/math/inline_025.svg" alt="\mathcal{O}(N)" /> | <img src="images/math/inline_016.svg" alt="\mathcal{O}(1)" /> | <img src="images/math/inline_027.svg" alt="\mathcal{O}(n)" /> |

โดยการทำ prefix sum ตั้งแต่ <img src="images/math/inline_028.svg" alt="1,2,\dots,M" /> จะใช้ time complexity <img src="images/math/inline_029.svg" alt="\mathcal{O}(MN)" /> ดังนั้นเราจึงต้องแบ่งคิดด้วยช่วงของ <img src="images/math/inline_013.svg" alt="M" /> ที่เหมาะสม เพื่อจะ balance <img src="images/math/inline_030.svg" alt="MN" /> กับ <img src="images/math/inline_031.svg" alt="Q\cdot\tfrac{N}{M}" /> ซึ่งค่าที่เหมาะสมที่สุดคือการเลือกแบ่งช่วง <img src="images/math/inline_032.svg" alt="M\leqslant \sqrt{n}" /> เพื่อทำ prefix sum และแบ่งช่วง <img src="images/math/inline_033.svg" alt="M&gt;\sqrt{n}" /> เพื่อ brute force หาผลรวมตรงๆ
สุดท้ายแล้วจะได้ time complexity ของวิธีการนี้เท่ากับ 


<p align="center"><img src="images/math/equation_001.svg" alt="Equation" /></p>

และ space complexity <img src="images/math/inline_034.svg" alt="\mathcal{O}\left(N\sqrt{N}\right)" />

# Remark
วิธีการในการแบ่งช่วงคิดเช่นนี้เรียกว่า [square root decomposition](https://usaco.guide/plat/sqrt?lang=cpp) ในกรณีข้อนี้ใช้เพื่อลด bottleneck ระหว่างสอง idea คือการทำ prefix sum และการ brute force ปกติเพื่อหาผลรวมตรงๆ

[Solution Code](https://github.com/Th1Thanakorn/TOI-solutions/blob/main/toi17/toi17_sequel.cpp)
