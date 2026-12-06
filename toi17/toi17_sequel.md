# TOI17 - Sequel

## Problem Summary
กำหนดให้ $N$ เป็นจำนวนเต็มบวก และให้ $a_1,a_2,\dots,a_N$ เป็นจำนวนเต็มบวก โดยโจทย์กำหนดว่าจะต้องตอบคำถามจำนวน $Q$ คำถาม โดยคำถามที่ $i$ ประกอบด้วยจำนวนเต็มบวกสามจำนวน $L,M,R$ และจะต้องส่งออก $a_{L+M}+a_{L+2M}+\cdots+a_{L+kM}$ เมื่อ $k$ เป็นจำนวนเต็มบวกมากที่สุดซึ่ง $L+kM\leqslant R$

## Subtask 1-2 (18 คะแนน)
สำหรับชุดทดสอบที่ 1 เราสามารถไล่ตอบคำถามแต่ละคำถามได้โดยการไล่หา $a_{L+M},a_{L+2M},\dots,a_{L+kM}$ ตามปกติ ซึ่งแต่ละ queries จะต้องคำนวณประมาณ $\tfrac{R-L}{M}\leqslant N$ ครั้ง ดังนั้นเราสามารถไล่ตอบด้วย time complexity $\mathcal{O}(Q\cdot N)$ และสำหรับชุดทดสอบที่ 2 เราจะต้องคำนวณเพียง 1 ครั้งต่อ query ซึ่งจะได้ time complexity $\mathcal{O}(Q)$

## Subtask 3-5 (49 คะแนน)
สำหรับชุดทดสอบเหล่านี้ หากเราคำนวณด้วยวิธีการเช่นเดียวกันกับกรณีด้านบนเราจะใช้ time complexity $\mathcal{O}(Q\cdot N)$ ซึ่งอาจไม่สามารถผ่าน subtask นี้ได้ แต่เราสามารถใช้ความที่ $M$ มีค่าน้อยเพื่อนำมาใช้ประโยชน์แทน เพื่อความง่ายจะขอยกตัวอย่างต่อไปนี้
- เมื่อ $M=1$ เราสังเกตว่าเราสามารถหาผลรวมของ $a_{L+1},a_{L+2},\dots,a_{R}$ ได้ภายใน $\mathcal{O}(1)$ ด้วยการใช้ prefix sum $\mathrm{sum}=\mathrm{pref}[R]-\mathrm{pref}[L-1]$
- เมื่อ $1<M\leqslant 10$ เราสามารถหาผลรวมของ $a_{L+M},a_{L+2M},\dots,a_{L+kM}$ ได้เช่นเดียวกันใน $\mathcal{O}(1)$ ด้วยการใช้ prefix sum โดยเราอาจจะนิยาม prefix sum แตกต่างจากเคส $M=1$ ได้โดยการให้ $pref[M][i][j]$ เป็นผลรวม $a_{i+M}+a_{i+2M}+\cdots+a_{i+jM}$ เมื่อ $i=0,1,\dots,M-1$ เป็นตำแหน่งเริ่ม
เราสังเกตว่าการนิยาม prefix sum ดังกล่าวจะมี space complexity $\mathcal{O}(10N)$ เพราะว่าแต่ละ $M=1,2,\dots,10$ จะต้องสร้างช่องรวมทั้งหมดประมาณ $M\cdot \tfrac{N}{M}$ ช่อง และเราก็สามารถคำนวณ prefix sum ได้ใน $\mathcal{O}(10N)$ เช่นกัน

## Final Solution
เราสามารถสังเกตได้จาก subtask ว่าถ้าหาก $M$ มีค่ามากๆ จะเป็นประโยชน์กว่าที่เราจะทำการหาตรงๆ แทนที่จะทำ prefix sum เพราะการทำ prefix sum จะหาได้ด้วย time complexity $\mathcal{O}(N)$ เสมอวำหรับทุกค่า $M$ และสังเกตได้ว่าถ้าหาก $M$ มีค่าน้อยๆ การทำ prefix sum จะเป็นประโยชน์มากกว่าเพราะสามารถตอบคำถามได้ใน $\mathcal{O}(1)$ นั่นคือสำหรับแต่ละ $M$ จะได้ตารางเปรียบเทียบดังนี้
| Algorithm | Time Complexity (Build) | Time Complexity (Query) | Space Complexity |
|:---|:---|:---|---:|
| Brute-force | - | $\mathcal{O}\left(\tfrac{N}{M}\right)$ | $\mathcal{O}(1)$ |
| Prefix sums | $\mathcal{O}(N)$ | $\mathcal{O}(1)$ | $\mathcal{O}(n)$ |

โดยการทำ prefix sum ตั้งแต่ $1,2,\dots,M$ จะใช้ time complexity $\mathcal{O}(MN)$ ดังนั้นเราจึงต้องแบ่งคิดด้วยช่วงของ $M$ ที่เหมาะสม เพื่อจะ balance $MN$ กับ $Q\cdot\tfrac{N}{M}$ ซึ่งค่าที่เหมาะสมที่สุดคือการเลือกแบ่งช่วง $M\leqslant \sqrt{n}$ เพื่อทำ prefix sum และแบ่งช่วง $M>\sqrt{n}$ เพื่อ brute force หาผลรวมตรงๆ
สุดท้ายแล้วจะได้ time complexity ของวิธีการนี้เท่ากับ $\mathcal{O}(\max(N,Q)\sqrt{N})$ และ space complexity $\mathcal{O}(N\sqrt{N})$

# Remark
วิธีการในการแบ่งช่วงคิดเช่นนี้เรียกว่า [square root decomposition](https://usaco.guide/plat/sqrt?lang=cpp) ในกรณีข้อนี้ใช้เพื่อลด bottleneck ระหว่างสอง idea คือการทำ prefix sum และการ brute force ปกติเพื่อหาผลรวมตรงๆ

[Solution Code](https://github.com/Th1Thanakorn/TOI-solutions/blob/main/toi17/toi17_sequel.cpp)
