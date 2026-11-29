# Minyoung Cha

**Biomedical Engineering BEng · King’s College London**

저는 생체의공학을 전공하고, 실험에서 측정한 데이터를 수학적 모델로 해석하는 연구를 했습니다. 졸업연구에서는 방사성의약품이 암세포 표면에 결합한 뒤 세포 안에서 어디에 얼마나 오래 머무르는지 분석했습니다.

## Development of kinetic models for targeted alpha therapy in neuroendocrine tumours

*BEng dissertation · April 2026 · MATLAB SimBiology*

[졸업논문 원문 읽기 · Full dissertation (PDF)](https://github.com/annie16078/annie16078/blob/main/Dissertation.pdf)

**연구 질문**  
두 신경내분비종양 세포주가 같은 방사성의약품을 흡수하더라도, 세포막·세포질·핵에 머무르는 양상은 어떻게 다를까?

**내가 한 일**  
납-203 표지 VMT-α-NET의 흡수·유출 데이터를 이용해 수용체 결합 모델을 만들었습니다. 이후 세포 내 유입, 세포 내 이동, 수용체 재순환을 포함하도록 모델을 확장했습니다. 비선형 최소제곱법으로 매개변수를 추정하고, 시간–활성 곡선 아래 면적(AUC)으로 구획별 누적 방사능을 비교했습니다.

**주요 결과**  
BON1+SSTR2와 AR42J 모두 세포질의 누적 방사능이 가장 컸고 핵의 기여는 작았습니다. AR42J에서는 BON1+SSTR2보다 세포막이 차지하는 비중이 컸습니다. 이 결과는 세포 수준의 선량을 추정할 때 세포 내 분포를 고려할 근거를 제공합니다.

<details>
<summary>Read the project summary in English</summary>

I developed a compartmental model in MATLAB SimBiology to study how two neuroendocrine tumour cell lines take up and retain lead-203-labelled VMT-α-NET. I fitted binding and trafficking parameters to uptake and efflux measurements, then integrated the activity curves to compare cellular compartments. Cytoplasmic activity dominated in both cell lines, while AR42J showed a larger membrane-associated fraction than BON1+SSTR2. These findings inform how intracellular tracer distribution can be represented in cellular dosimetry models.

</details>
