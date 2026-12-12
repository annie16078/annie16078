유방암 재발 예측 모델 비교
==================================

*King’s College London · Biomedical Engineering*

유방암 환자 기록 198건을 바탕으로 치료 후 재발 여부를 예측하는 네 가지 모델을 비교했습니다. 세포핵의 크기와 형태, 종양 크기, 전이가 확인된 액와 림프절 수 등 32개 변수를 학습에 사용했습니다.

[Python 분석 코드와 실행 결과 보기](recurrence-prediction.ipynb)

## 모델별 예측 성능

Logistic Regression과 Random Forest는 모두 198건 중 151건을 정확히 분류했습니다. 재발 사례 93건 중 Random Forest는 72건을, Logistic Regression은 69건을 찾아냈습니다. 비재발 사례 105건 중 재발로 잘못 분류한 건수는 각각 26건과 23건이었습니다.

| 모델 | 정확도 | 위음성(건) | 위양성(건) |
| --- | ---: | ---: | ---: |
| Logistic Regression | 76.3% | 24 | 23 |
| Random Forest | 76.3% | 21 | 26 |
| AdaBoost | 75.3% | 25 | 24 |
| Neural Network | 70.7% | 28 | 30 |
| 모든 사례를 비재발로 예측한 경우 | 53.0% | 93 | 0 |

네 모델 중 민감도는 Random Forest가 77.4%로 가장 높았고, 특이도는 Logistic Regression이 78.1%로 가장 높았습니다.

![유방암 재발 예측 모델별 민감도와 특이도 비교](model-comparison.png)

## 분석과 검증

주성분 분석(PCA) 결과, 첫 두 주성분이 전체 분산의 56.2%를 설명했습니다. 재발군과 비재발군의 차이를 변수별로 비교했을 때 분산분석의 F값이 가장 높은 두 변수는 `Worst Radius`(67.58)와 `Worst Perimeter`(64.87)였습니다.

네 모델에 동일한 5겹 교차검증을 적용했습니다. 재발과 비재발 사례의 비율이 비슷하도록 데이터를 다섯 그룹으로 나눈 뒤, 네 그룹으로 학습하고 나머지 한 그룹으로 성능을 평가했습니다. 평가 그룹을 바꿔 가며 각 사례를 한 번씩 검증했습니다.

Logistic Regression, Random Forest, AdaBoost의 세부 설정은 학습 데이터 안에서 3겹 교차검증으로 결정했습니다. 데이터를 표준화할 때도 각 단계의 학습 데이터에서 계산한 평균과 표준편차만 사용했습니다.

Neural Network는 기존 PyTorch 모델의 구조를 유지해 scikit-learn으로 다시 구현했습니다. 세 개의 히든 레이어에 뉴런을 각각 32개, 16개, 4개 배치했습니다. 평가 그룹을 바꿀 때마다 모델을 초기화한 뒤 학습 데이터 전체를 50회 반복 학습했습니다.

원본 데이터에는 추적 관찰 기간과 재발까지 걸린 시간이 기록돼 있지 않아 재발 여부만 예측했습니다.

<details>
<summary>Read the project summary in English</summary>

### Predicting breast cancer recurrence

This project builds on a biomedical engineering assignment. The original data consist of 198 records from the version of the Wisconsin Prognostic Breast Cancer dataset supplied for this analysis. The four classifiers use 32 features, including nuclear morphology, tumour size and the number of positive axillary lymph nodes.

Logistic regression and the random forest both achieved 76.3% accuracy. The forest detected 72 of 93 recurrences, three more than logistic regression, but also produced three additional false positives. AdaBoost achieved 75.3% accuracy and the neural network achieved 70.7%.

All four models used the same five stratified outer folds. An inner three-fold search tuned the first three models, with scaling fitted within the relevant training partitions. The neural network used the original hidden-layer sizes and fixed training settings. These results describe internal validation on 198 records. The target was recorded recurrence status, with no specified prediction horizon.

</details>

## 실행 방법

위 표와 그래프는 원본 데이터 198건을 분석한 결과입니다. 개별 환자 기록은 공개 저장소에서 제외했습니다.

- 내려받은 코드를 바로 실행하면 합성 데이터가 자동으로 생성되고 결과에 `Synthetic demo`가 표시됩니다.
- 원본 데이터로 결과를 재현하려면 실행 전에 프로젝트 폴더 안에 `datasets/` 폴더를 만들고 `dataset.csv`, `labels.csv`, `names.csv`를 넣습니다. 이때 결과에는 `Original data`가 표시됩니다.

터미널에서 프로젝트 폴더로 이동한 뒤 아래 명령을 순서대로 실행합니다.

```bash
python -m pip install -r requirements.txt
jupyter lab recurrence-prediction.ipynb
```

JupyterLab에서 `recurrence-prediction.ipynb` 파일이 열리면 `Run → Run All Cells`를 선택해 전체 코드를 실행합니다.
