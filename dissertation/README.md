# Modelling radioligand uptake in neuroendocrine tumour cells

*BEng dissertation, King’s College London · 2026.04*

**Tools and methods**　MATLAB · SimBiology · Kinetic modelling · Parameter estimation · Least-squares fitting

[Read the dissertation (PDF)](./Dissertation.pdf)

Two cells could take up the same amount of a radioligand and still differ in where it ends up. That distinction matters for targeted alpha therapy because alpha particles travel such short distances. For my dissertation, I wanted to know how much of the activity stayed at the cell surface and how much moved into the cytoplasm or the nucleus.

I worked with measurements of ²⁰³Pb-labelled VMT-α-NET from two cell lines, BON1+SSTR2 and AR42J. Both express the SSTR2 receptor that the radioligand binds to. The lab supplied the experimental data. My part was to build and fit the models in MATLAB SimBiology.

## What the uptake curve could tell me

I started with a model of binding at the cell surface, fitting it to measurements of uptake and efflux. To follow the radioligand further, I added movement into and within the cell, along with the return of receptors to the surface. For that second model I estimated the rate constants from the uptake data alone.

At first the fit was dominated by the largest readings. To see why, imagine overestimating two measurements by 10% each. If one reading is ten times as large, its absolute error is ten times as large too. I switched from a constant to a proportional error model so the fit would give more weight to relative errors at the low end.

## Why the two membrane values stood out

The cytoplasm accounted for the largest share in both cell lines. The contrast was at the membrane, which accounted for a little under half of the total in AR42J and about an eighth in BON1+SSTR2.

| Cell line | Membrane share of time-integrated activity |
| --- | ---: |
| BON1+SSTR2 | 12.8% |
| AR42J | 44.1% |

To get those percentages, I took the area under each modelled activity curve and divided it by the sum for the membrane, cytoplasm and nucleus. The nucleus accounted for less than 2% in either cell line. Table 3.4 in the dissertation gives the full breakdown. These estimates describe activity accumulated over time. Calculating absorbed dose would take a further step.

---

<details>
<summary><strong>한국어로 읽기</strong></summary>

## 신경내분비종양 표적 알파 치료를 위한 방사성 리간드 흡수 모델링

*King’s College London 의공학 학사 졸업연구 · 2026.04*

**사용 도구와 분석 방법**　MATLAB · SimBiology · 동역학 모델링 · 매개변수 추정 · 최소제곱법

[졸업논문 원문 보기 (PDF)](./Dissertation.pdf)

방사성의약품의 총흡수량만 보면 약물이 세포막에 머물렀는지, 핵까지 들어갔는지 구분하기 어렵습니다. 알파 입자는 이동 거리가 짧아 약물이 머무는 위치가 중요합니다. 그래서 졸업연구에서는 세포막과 세포질, 핵을 나눠 각 부위에 방사능이 얼마나 누적되는지 추정해 봤습니다.

연구실에서 제공한 자료에는 두 세포주(BON1+SSTR2, AR42J)가 ²⁰³Pb로 표지한 VMT-α-NET을 시간에 따라 얼마나 흡수하는지 담겨 있습니다. 두 세포주 모두 이 약물이 결합하는 SSTR2 수용체를 발현합니다. 저는 이 자료를 가지고 MATLAB SimBiology에서 동역학 모델을 만들었습니다.

### 측정값이 작은 구간을 다시 살펴본 이유

처음에는 약물이 세포 표면의 수용체에 결합하는 과정을 모델링해 흡수량과 유출량 측정값에 맞췄습니다. 세포 안에서 벌어지는 일까지 살펴보려면 약물이 세포 안으로 들어가 이동하는 과정과 수용체가 세포 표면으로 돌아오는 과정도 필요했습니다. 두 번째 모델의 속도상수는 흡수 자료만으로 추정했습니다.

모델을 실험값에 맞추면서 한 가지 문제가 눈에 띄었습니다. 예를 들어 모델이 두 측정값을 모두 10%씩 높게 예측해도, 측정값이 열 배인 쪽은 오차의 절댓값도 열 배가 됩니다. 처음에는 측정 오차의 크기를 일정하다고 가정했기 때문에 큰 측정값 몇 개가 모델에 유독 큰 영향을 미쳤습니다. 작은 값에서 어긋난 정도도 비율에 맞게 반영하려고 비례 오차 모형으로 바꿨습니다.

### 세포막에서 드러난 차이

두 세포주 모두 방사능이 가장 많이 누적된 곳은 세포질입니다. 그런데 세포막의 비중을 보면 AR42J에서는 절반에 가깝고 BON1+SSTR2에서는 8분의 1 정도입니다.

| 세포주 | 전체 누적 방사능 중 세포막의 비중 |
| --- | ---: |
| BON1+SSTR2 | 12.8% |
| AR42J | 44.1% |

표의 비율을 구할 때는 각 부위의 시간별 방사능 곡선 아래 면적을 구한 뒤 세 부위의 면적을 합한 값으로 나눴습니다. 핵의 비중은 두 세포주 모두 2% 미만이었습니다. 졸업논문 표 3.4에 부위별 추정치를 정리해 두었습니다. 이 수치는 시간에 따라 누적된 방사능의 분포를 뜻하며 흡수선량은 별도로 계산해야 합니다.

</details>
