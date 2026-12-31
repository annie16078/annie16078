# Development of kinetic models for targeted alpha therapy in neuroendocrine tumours

*BEng dissertation, King’s College London · April 2026*

[Read the dissertation (PDF)](./Dissertation.pdf)

Alpha particles travel only a short distance in tissue, so it matters where a radiopharmaceutical accumulates within a cell. For my dissertation, I studied how the distribution of ²⁰³Pb-labelled VMT-α-NET changed over time in two cell lines that express the SSTR2 receptor, BON1+SSTR2 and AR42J.

## Fitting the models

I used experimental data supplied by the lab to fit two models in MATLAB SimBiology. I first modelled binding to SSTR2 at the cell surface and fitted the model to both uptake and efflux measurements. I then added internalisation, transport within the cell and receptor recycling. For this extended model, I estimated the rate constants from the uptake data alone.

With a constant error model, the largest measurements dominated the least-squares fit. I switched to a proportional error model so that deviations at lower activity levels carried more weight.

## Where the activity accumulated

I integrated each modelled activity curve over time and compared the shares of total activity at the membrane, in the cytoplasm and in the nucleus. The cytoplasm accounted for the largest share in both cell lines. The two cell lines differed in how much activity remained at the membrane.

| Cell line | Membrane share of time-integrated activity |
| --- | ---: |
| BON1+SSTR2 | 12.8% |
| AR42J | 44.1% |

The nucleus accounted for less than 2% in each cell line. These percentages describe the modelled distribution of time-integrated activity (Table 3.4). Estimating absorbed dose would require a separate calculation.

---

<details>
<summary><strong>한국어로 읽기</strong></summary>

## 신경내분비종양의 표적 알파 치료를 위한 동역학 모델 개발

*King’s College London 의공학 학사 졸업논문 · 2026년 4월*

[졸업논문 원문 보기 (PDF)](./Dissertation.pdf)

알파 입자는 조직 안에서 이동하는 거리가 짧습니다. 그만큼 방사성의약품이 세포의 어느 부위에 모이는지가 중요합니다. 졸업연구에서는 SSTR2 수용체를 발현하는 두 세포주 BON1+SSTR2와 AR42J를 대상으로, ²⁰³Pb로 표지한 VMT-α-NET의 분포가 시간에 따라 어떻게 달라지는지 비교했습니다.

### 실험값에 맞춰 모델을 조정한 과정

연구실에서 제공한 실험 자료를 바탕으로 MATLAB SimBiology에서 두 가지 모델을 만들었습니다. 먼저 세포 표면의 SSTR2 수용체에 약물이 결합하는 과정을 모델링하고 흡수·유출 측정값에 맞췄습니다. 여기에 약물이 세포 안으로 들어가 이동하는 과정과 수용체가 세포 표면으로 돌아오는 과정을 추가했습니다. 이 확장 모델의 속도상수는 흡수 자료만으로 추정했습니다.

처음에는 측정 오차의 크기가 일정하다고 가정하고 최소제곱법을 적용했는데, 측정값이 큰 구간이 추정 결과에 지나치게 큰 영향을 미쳤습니다. 방사능이 낮은 구간의 차이도 충분히 반영할 수 있도록 비례 오차 모델로 바꿨습니다.

### 세포주에 따른 방사능 분포 차이

모델에서 얻은 시간별 방사능 곡선의 면적을 구해 세포막, 세포질, 핵의 누적 방사능을 비교했습니다. 두 세포주 모두 세포질의 비중이 가장 컸습니다. 세포막이 차지하는 비중은 세포주에 따라 달랐습니다.

| 세포주 | 전체 누적 방사능 중 세포막의 비중 |
| --- | ---: |
| BON1+SSTR2 | 12.8% |
| AR42J | 44.1% |

핵의 비중은 두 세포주 모두 2% 미만이었습니다. 논문 표 3.4의 수치는 모델로 추정한 누적 방사능의 분포를 나타냅니다. 흡수선량을 구하려면 별도의 계산이 필요합니다.

</details>
