# TOI17 - Sequel

## Problem Summary
กำหนดให้ <img src="images/math/inline_001.svg" alt="N" align="middle" /> เป็นจำนวนเต็มบวก และให้ <img src="images/math/inline_002.svg" alt="a_1,a_2,\dots,a_N" align="middle" /> เป็นจำนวนเต็มบวก โดยโจทย์กำหนดว่าจะต้องตอบคำถามจำนวน <img src="images/math/inline_003.svg" alt="Q" align="middle" /> คำถาม โดยคำถามที่ <img src="images/math/inline_004.svg" alt="i" align="middle" /> ประกอบด้วยจำนวนเต็มบวกสามจำนวน <img src="images/math/inline_005.svg" alt="L,M,R" align="middle" /> และจะต้องส่งออก <img src="images/math/inline_006.svg" alt="a_{L+M}+a_{L+2M}+\cdots+a_{L+kM}" align="middle" /> เมื่อ <img src="images/math/inline_007.svg" alt="k" align="middle" /> เป็นจำนวนเต็มบวกมากที่สุดซึ่ง <img src="images/math/inline_008.svg" alt="L+kM\leqslant R" align="middle" />

## Subtask 1-2 (18 คะแนน)
สำหรับชุดทดสอบที่ 1 เราสามารถไล่ตอบคำถามแต่ละคำถามได้โดยการไล่หา <img src="images/math/inline_009.svg" alt="a_{L+M},a_{L+2M},\dots,a_{L+kM}" align="middle" /> ตามปกติ ซึ่งแต่ละ queries จะต้องคำนวณประมาณ <img src="images/math/inline_010.svg" alt="\tfrac{R-L}{M}\leqslant N" align="middle" /> ครั้ง ดังนั้นเราสามารถไล่ตอบด้วย time complexity <img src="images/math/inline_011.svg" alt="\mathcal{O}(Q\cdot N)" align="middle" /> และสำหรับชุดทดสอบที่ 2 เราจะต้องคำนวณเพียง 1 ครั้งต่อ query ซึ่งจะได้ time complexity <img src="images/math/inline_012.svg" alt="\mathcal{O}(Q)" align="middle" />

## Subtask 3-5 (49 คะแนน)
สำหรับชุดทดสอบเหล่านี้ หากเราคำนวณด้วยวิธีการเช่นเดียวกันกับกรณีด้านบนเราจะใช้ time complexity <img src="images/math/inline_011.svg" alt="\mathcal{O}(Q\cdot N)" align="middle" /> ซึ่งอาจไม่สามารถผ่าน subtask นี้ได้ แต่เราสามารถใช้ความที่ <img src="images/math/inline_013.svg" alt="M" align="middle" /> มีค่าน้อยเพื่อนำมาใช้ประโยชน์แทน เพื่อความง่ายจะขอยกตัวอย่างต่อไปนี้
- เมื่อ <img src="images/math/inline_014.svg" alt="M=1" align="middle" /> เราสังเกตว่าเราสามารถหาผลรวมของ <img src="images/math/inline_015.svg" alt="a_{L+1},a_{L+2},\dots,a_{R}" align="middle" /> ได้ภายใน <img src="images/math/inline_016.svg" alt="\mathcal{O}(1)" align="middle" /> ด้วยการใช้ prefix sum <img src="images/math/inline_017.svg" alt="\mathrm{sum}=\mathrm{pref}[R]-\mathrm{pref}[L-1]" align="middle" />
- เมื่อ <img src="images/math/inline_018.svg" alt="1\leqslant M\leqslant 10" align="middle" /> เราสามารถหาผลรวมของ <img src="images/math/inline_009.svg" alt="a_{L+M},a_{L+2M},\dots,a_{L+kM}" align="middle" /> ได้เช่นเดียวกันใน <img src="images/math/inline_016.svg" alt="\mathcal{O}(1)" align="middle" /> ด้วยการใช้ prefix sum โดยเราอาจจะนิยาม prefix sum แตกต่างจากเคส <img src="images/math/inline_014.svg" alt="M=1" align="middle" /> ได้โดยการให้ <img src="images/math/inline_019.svg" alt="pref[M][i][j]" align="middle" /> เป็นผลรวม <img src="images/math/inline_020.svg" alt="a_{i+M}+a_{i+2M}+\cdots+a_{i+jM}" align="middle" /> เมื่อ <img src="images/math/inline_021.svg" alt="i=0,1,\dots,M-1" align="middle" /> เป็นตำแหน่งเริ่ม
เราสังเกตว่าการนิยาม prefix sum ดังกล่าวจะมี space complexity <img src="images/math/inline_022.svg" alt="\mathcal{O}(10N)" align="middle" /> เพราะว่าแต่ละ <img src="images/math/inline_023.svg" alt="M=1,2,\dots,10" align="middle" /> จะต้องสร้างช่องรวมทั้งหมดประมาณ <img src="images/math/inline_024.svg" alt="M\cdot \tfrac{N}{M}" align="middle" /> ช่อง และเราก็สามารถคำนวณ prefix sum ได้ใน <img src="images/math/inline_022.svg" alt="\mathcal{O}(10N)" align="middle" /> เช่นกัน

## Final Solution
เราสามารถสังเกตได้จาก subtask ว่าถ้าหาก <img src="images/math/inline_013.svg" alt="M" align="middle" /> มีค่ามากๆ จะเป็นประโยชน์กว่าที่เราจะทำการหาตรงๆ แทนที่จะทำ prefix sum เพราะการทำ prefix sum จะหาได้ด้วย time complexity <img src="images/math/inline_025.svg" alt="\mathcal{O}(N)" align="middle" /> เสมอวำหรับทุกค่า <img src="images/math/inline_013.svg" alt="M" align="middle" /> และสังเกตได้ว่าถ้าหาก <img src="images/math/inline_013.svg" alt="M" align="middle" /> มีค่าน้อยๆ การทำ prefix sum จะเป็นประโยชน์มากกว่าเพราะสามารถตอบคำถามได้ใน <img src="images/math/inline_016.svg" alt="\mathcal{O}(1)" align="middle" /> นั่นคือสำหรับแต่ละ <img src="images/math/inline_013.svg" alt="M" align="middle" /> จะได้ตารางเปรียบเทียบดังนี้

| Algorithm | Time Complexity (Build) | Time Complexity (Query) | Space Complexity |
|:---|:---|:---|:---|
| Brute-force | - | <img src="images/math/inline_026.svg" alt="\mathcal{O}\left(\tfrac{N}{M}\right)" align="middle" /> | <img src="images/math/inline_016.svg" alt="\mathcal{O}(1)" align="middle" /> |
| Prefix sums | <img src="images/math/inline_025.svg" alt="\mathcal{O}(N)" align="middle" /> | <img src="images/math/inline_016.svg" alt="\mathcal{O}(1)" align="middle" /> | <img src="images/math/inline_027.svg" alt="\mathcal{O}(n)" align="middle" /> |

โดยการทำ prefix sum ตั้งแต่ <img src="images/math/inline_028.svg" alt="1,2,\dots,M" align="middle" /> จะใช้ time complexity <img src="images/math/inline_029.svg" alt="\mathcal{O}(MN)" align="middle" /> ดังนั้นเราจึงต้องแบ่งคิดด้วยช่วงของ <img src="images/math/inline_013.svg" alt="M" align="middle" /> ที่เหมาะสม เพื่อจะ balance <img src="images/math/inline_030.svg" alt="MN" align="middle" /> กับ <img src="images/math/inline_031.svg" alt="Q\cdot\tfrac{N}{M}" align="middle" /> ซึ่งค่าที่เหมาะสมที่สุดคือการเลือกแบ่งช่วง <img src="images/math/inline_032.svg" alt="M\leqslant \sqrt{n}" align="middle" /> เพื่อทำ prefix sum และแบ่งช่วง <img src="images/math/inline_033.svg" alt="M&gt;\sqrt{n}" align="middle" /> เพื่อ brute force หาผลรวมตรงๆ
สุดท้ายแล้วจะได้ time complexity ของวิธีการนี้เท่ากับ 

![Equation](images/math/equation_001.svg)
และ space complexity <img src="images/math/inline_034.svg" alt="\mathcal{O}\left(N\sqrt{N}\right)" align="middle" />

# Remark
วิธีการในการแบ่งช่วงคิดเช่นนี้เรียกว่า [square root decomposition](https://usaco.guide/plat/sqrt?lang=cpp) ในกรณีข้อนี้ใช้เพื่อลด bottleneck ระหว่างสอง idea คือการทำ prefix sum และการ brute force ปกติเพื่อหาผลรวมตรงๆ

[Solution Code](https://github.com/Th1Thanakorn/TOI-solutions/blob/main/toi17/toi17_sequel.cpp)
