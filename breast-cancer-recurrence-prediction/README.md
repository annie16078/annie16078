유방암 재발 예측 모델 비교
==================================

*King’s College London · Biomedical Engineering*

유방암 치료 후 재발 여부를 예측하기 위해 환자 기록 198건을 분석하고 네 가지 모델의 성능을 비교했습니다. 각 모델의 학습에는 nuclear morphology, tumour size, number of positive axillary lymph nodes 등 32개 변수를 사용했습니다.

[Python 분석 코드와 실행 결과 보기](recurrence-prediction.ipynb)

## 모델별 예측 성능

Logistic Regression과 Random Forest는 모두 198건 중 151건을 정확히 분류했습니다. 재발 93건 중 Random Forest는 72건을, Logistic Regression은 69건을 찾아냈습니다. 비재발 105건 중 재발로 잘못 분류한 사례는 각각 26건과 23건이었습니다.

| Model | Accuracy | False Negatives | False Positives |
| --- | ---: | ---: | ---: |
| Logistic Regression | 76.3% | 24 | 23 |
| Random Forest | 76.3% | 21 | 26 |
| AdaBoost | 75.3% | 25 | 24 |
| Neural Network | 70.7% | 28 | 30 |
| Majority Class Baseline | 53.0% | 93 | 0 |

네 모델 중 Sensitivity는 Random Forest가 77.4%로 가장 높았고, Specificity는 Logistic Regression이 78.1%로 가장 높았습니다.

![Sensitivity and Specificity for Breast Cancer Recurrence Prediction](model-comparison.png)

## 분석과 검증

*Machine Learning for Biomedical Applications* 과제에서 작성한 코드를 바탕으로 네 모델을 동일한 조건에서 평가하도록 검증 방식을 재설계했습니다.

Principal Component Analysis (PCA) 결과, PC1과 PC2가 전체 분산의 56.2%를 설명했습니다. 각 변수와 재발 여부의 연관성을 비교했을 때 ANOVA F-statistic은 Worst Radius(67.58)와 Worst Perimeter(64.87)에서 가장 높았습니다.

네 모델에 동일한 stratified 5-fold cross-validation을 적용했습니다. 매번 4개 fold로 학습하고 나머지 1개 fold에서 성능을 평가했습니다. Logistic Regression, Random Forest, AdaBoost의 hyperparameter는 학습 데이터 안에서만 3-fold cross-validation으로 선택했습니다. 각 단계에서 StandardScaler는 학습에 사용하는 데이터로만 평균과 표준편차를 계산했습니다.

Neural Network는 기존 PyTorch 모델의 hidden layer 구조(32, 16, 4)를 유지해 scikit-learn으로 다시 구현했습니다. 모든 fold에서 동일한 설정으로 50 epochs 동안 학습했습니다.

위 수치는 수업용 데이터 198건에 대한 internal validation 결과입니다. 원본 데이터에 follow-up duration과 time to recurrence가 포함되지 않아 기록된 재발 여부를 예측 대상으로 삼았습니다.

<details>
<summary>Read the project summary in English</summary>

### Predicting breast cancer recurrence

This project revisits a biomedical engineering assignment using the coursework version of the Wisconsin Prognostic Breast Cancer dataset. The analysis compares four classifiers using 32 features, including nuclear morphology, tumour size and the number of positive axillary lymph nodes.

Logistic regression and the random forest both achieved 76.3% accuracy. The forest detected 72 of 93 recurrences, three more than logistic regression, but also produced three additional false positives. AdaBoost achieved 75.3% accuracy and the neural network achieved 70.7%.

All four models used the same five stratified outer folds. An inner three-fold search tuned the first three models, with scaling fitted within the relevant training partitions. The neural network used the original hidden-layer sizes and fixed training settings. These results describe internal validation on 198 records. The target was recorded recurrence status, with no specified prediction horizon.

</details>

## 실행 방법

Python 3.13 환경에서 이 폴더를 열고 아래 명령을 실행한 뒤 노트북의 모든 셀을 순서대로 실행합니다.

```bash
python -m pip install -r requirements.txt
jupyter lab recurrence-prediction.ipynb
```

노트북에 저장된 표와 그래프는 수업용 원본 데이터로 계산했습니다. 개별 기록은 공개본에서 제외했습니다. `datasets/` 폴더가 없으면 synthetic data로 실행되며, 출력에는 `Synthetic demo`가 표시됩니다. 원본 파일을 보유한 경우 `datasets/`에 `dataset.csv`, `labels.csv`, `names.csv`를 넣으면 위 결과를 재현할 수 있습니다.
