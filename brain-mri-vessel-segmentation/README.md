# 뇌 MRI 혈관 분할

감수성강조영상(SWI)에서는 혈관이 주변 조직보다 어둡게 보입니다. 이 과제에서는 MRI 한 단면의 밝기 분포를 두 개의 가우시안 성분으로 나누고, 평균 밝기가 낮은 성분을 혈관 후보로 정했습니다. 각 픽셀에 하나의 라벨을 붙이는 방법과 혈관 성분에 속할 확률을 지도로 표현하는 방법을 비교했습니다.

[분석 노트북](./vessel-segmentation.ipynb) · Python, NumPy, scikit-learn, SciPy, Matplotlib

## 분석 결과

배경의 0값을 제외하고 모델을 적합했을 때 혈관 후보 성분의 혼합 비중은 약 26.5%였습니다. 좌표 (200, 200)의 밝기는 142였고, 이 픽셀이 혈관 후보 성분에 속할 사후확률은 약 2.8%였습니다. 아래 곡선은 같은 모델에서 입력 밝기에 따라 이 확률이 어떻게 달라지는지 보여줍니다. 점은 위 픽셀에 해당합니다.

![SWI 밝기에 따른 혈관 후보 성분의 사후확률](./vessel-probability.png)

이 값은 영상 밝기에 근거한 모델 추정치입니다. 수작업으로 표시한 혈관과의 일치도는 이 분석에서 평가하지 않았습니다. 노트북은 호환되는 2차원 SWI 배열을 `datasets/brainSWI.npy`에 두고 위에서부터 실행할 수 있습니다. 원본 MRI는 배포 자료에서 제외했습니다.

<details>
<summary>English summary</summary>

A two-component Gaussian mixture model was fitted to non-zero pixel intensities in a susceptibility-weighted MR slice. The darker component was used as a vessel candidate. The notebook compares a binary segmentation with posterior probability and likelihood maps, then works through the posterior for a single pixel.

</details>
