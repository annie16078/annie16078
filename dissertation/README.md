# Minyoung Cha

**Biomedical Engineering BEng · King’s College London**

King’s College London에서 생체의공학을 전공했습니다. 졸업연구에서는 방사성의약품이 종양 세포에 흡수된 뒤 어디에 얼마나 오래 머무르는지 살펴봤습니다.

## Development of kinetic models for targeted alpha therapy in neuroendocrine tumours

*BEng dissertation · April 2026 · MATLAB SimBiology*

[졸업논문 원문 읽기 · Full dissertation (PDF)](https://github.com/annie16078/annie16078/blob/main/Dissertation.pdf)

**연구 배경**  
알파 입자는 이동 거리가 짧아 방사성의약품이 세포 안 어디에 머무르는지가 중요합니다. 이 연구에서는 두 신경내분비종양 세포주(BON1+SSTR2, AR42J)에서 같은 방사성의약품의 분포가 시간에 따라 어떻게 달라지는지 비교했습니다.

**모델링과 분석**  
먼저 MATLAB SimBiology에서 ²⁰³Pb로 표지한 VMT-α-NET이 세포 표면의 SSTR2 수용체에 결합하는 과정을 모델링했습니다. 여기에 약물이 세포 안으로 들어가 이동하는 과정과 수용체가 세포 표면으로 돌아오는 과정을 추가했습니다. 실험에서 측정한 흡수·유출 데이터에 모델을 맞춰 비선형 최소제곱법으로 속도상수를 추정하고, 시간에 따른 방사능 곡선의 면적(AUC)을 구해 세포막·세포질·핵의 누적 방사능을 비교했습니다.

**주요 결과**  
두 세포주 모두 누적 방사능은 세포질에서 가장 높았고, 핵이 차지하는 비중은 작았습니다. 전체 누적 방사능에서 세포막이 차지하는 비율은 BON1+SSTR2보다 AR42J에서 높았습니다.

<details>
<summary>Read the project summary in English</summary>

I used MATLAB SimBiology to model how two neuroendocrine tumour cell lines, BON1+SSTR2 and AR42J, take up and retain ²⁰³Pb-labelled VMT-α-NET. I started with binding to the SSTR2 receptor, then extended the model to include internalisation, intracellular transport and receptor recycling. After fitting the model to uptake and efflux measurements, I compared the area under the activity curve for each cellular compartment. In both cell lines, the cytoplasm accounted for the largest share of cumulative activity and the nucleus contributed little. The membrane-associated share was higher in AR42J than in BON1+SSTR2.

</details>
