# Comparing four models for breast cancer recurrence

*Biomedical Engineering, King’s College London*

Logistic regression and random forest each classified 151 of 198 records correctly. I wanted to see which cases they missed. Of the 93 recorded recurrences, the random forest detected 72 and logistic regression detected 69. The random forest also flagged three more of the 105 non-recurrences incorrectly.

[Open the Python notebook and saved results](./recurrence-prediction.ipynb)

## Results on the course dataset

| Model | Accuracy | False negatives | False positives |
| --- | ---: | ---: | ---: |
| Logistic regression | 76.3% | 24 | 23 |
| Random forest | 76.3% | 21 | 26 |
| AdaBoost | 75.3% | 25 | 24 |
| Multilayer perceptron | 70.7% | 28 | 30 |
| Always predict no recurrence | 53.0% | 93 | 0 |

Of the four models, random forest had the highest sensitivity (77.4%) and logistic regression the highest specificity (78.1%). These are internal cross-validation results. The records do not share a single follow-up period, so the figures do not describe recurrence risk at a fixed time after treatment.

![Sensitivity and specificity for the four classifiers](./model-comparison.png)

## How I compared the models

I used the version of the Wisconsin Prognostic Breast Cancer dataset supplied for the course. The 32 features included measurements of cell nuclei, tumour size and the number of positive axillary lymph nodes.

In the exploratory analysis, the first two principal components explained 56.2% of the variance. The two highest ANOVA F-statistics were for `Worst Radius` (67.58) and `Worst Perimeter` (64.87). I kept all 32 original features for classification.

In my first analysis, I used a different train/test split for the neural network. To make the comparison fair, I reimplemented the PyTorch network in scikit-learn and evaluated all four models on the same five stratified folds. Each record served as a test case once.

- I tuned logistic regression, random forest and AdaBoost by three-fold cross-validation within each training fold. Wherever I standardised features, I calculated the mean and standard deviation on the relevant training partition only.
- For the neural network, I kept the three hidden layers of 32, 16 and 4 units. I trained a new network for 50 epochs on each training fold.

## Running the notebook

From this directory, run the commands below and select **Run All Cells** in JupyterLab.

```bash
python -m pip install -r requirements.txt
jupyter lab recurrence-prediction.ipynb
```

The original records are not included. For a demonstration with synthetic data, run the notebook without a `datasets/` directory. Creating even an empty directory tells the notebook to look for the original files (`dataset.csv`, `labels.csv` and `names.csv`). The synthetic run illustrates the analysis and will produce different scores.

---

<details>
<summary><strong>한국어로 읽기</strong></summary>

## 유방암 재발 예측 모델 4종 비교

*King’s College London 의공학 전공 프로젝트*

로지스틱 회귀와 랜덤 포레스트는 환자 기록 198건 중 똑같이 151건을 맞혔습니다. 두 모델이 어떤 경우에 틀렸는지 나눠 봤습니다. 재발 93건 중 랜덤 포레스트는 72건, 로지스틱 회귀는 69건을 찾아냈습니다. 반면 비재발 105건 중 재발로 잘못 분류한 경우는 랜덤 포레스트가 3건 더 많았습니다.

[Python 분석 코드와 저장된 실행 결과 보기](./recurrence-prediction.ipynb)

### 수업에서 제공한 자료로 평가한 결과

| 모델 | 정확도 | 위음성(건) | 위양성(건) |
| --- | ---: | ---: | ---: |
| 로지스틱 회귀 | 76.3% | 24 | 23 |
| 랜덤 포레스트 | 76.3% | 21 | 26 |
| AdaBoost | 75.3% | 25 | 24 |
| 다층 퍼셉트론 | 70.7% | 28 | 30 |
| 모두 비재발로 예측한 경우 | 53.0% | 93 | 0 |

네 모델 중 민감도는 랜덤 포레스트가 77.4%로, 특이도는 로지스틱 회귀가 78.1%로 가장 높았습니다. 표는 같은 자료 안에서 교차검증한 결과입니다. 환자별 추적 기간이 달라 치료 후 특정 시점까지의 재발 위험을 나타내는 수치로 해석하기는 어렵습니다.

![네 모델의 민감도와 특이도 비교](./model-comparison.png)

### 네 모델의 평가 조건을 맞춘 방법

수업에서 제공한 Wisconsin Prognostic Breast Cancer 자료를 사용했습니다. 세포핵의 크기와 모양, 종양 크기, 전이가 확인된 액와 림프절 수 등 32개 변수가 담겨 있습니다.

자료의 특성을 살펴보니 첫 두 주성분이 전체 분산의 56.2%를 설명했습니다. 분산분석에서 F값이 가장 큰 두 변수는 `Worst Radius`(67.58)와 `Worst Perimeter`(64.87)였습니다. 실제 분류 모델에는 원래 변수 32개를 모두 사용했습니다.

처음에는 신경망만 학습용과 평가용 자료를 다르게 나눴습니다. 모델별 성능을 같은 조건에서 비교하기 위해 PyTorch로 작성했던 신경망을 scikit-learn으로 다시 구현했습니다. 재발과 비재발의 비율을 유지한 채 자료를 다섯 묶음으로 나누고, 네 모델 모두 같은 순서로 각 묶음을 한 번씩 평가에 사용했습니다.

- 로지스틱 회귀, 랜덤 포레스트, AdaBoost는 각 회차의 학습 자료 안에서 다시 3겹 교차검증을 거쳐 세부 설정을 정했습니다. 변수를 표준화할 때도 해당 단계의 학습 자료에서만 평균과 표준편차를 구했습니다.
- 신경망은 기존처럼 은닉층 세 개에 뉴런을 각각 32개, 16개, 4개씩 배치했습니다. 평가 묶음이 바뀔 때마다 모델을 새로 초기화해 학습 자료 전체를 50회씩 반복 학습했습니다.

### 노트북 실행 방법

이 프로젝트 폴더에서 아래 명령을 실행한 뒤 JupyterLab에서 **Run All Cells**를 선택합니다.

```bash
python -m pip install -r requirements.txt
jupyter lab recurrence-prediction.ipynb
```

원자료는 저장소에 포함하지 않았습니다. 합성 데이터로 실행하려면 `datasets/` 폴더를 만들지 마세요. 빈 폴더라도 있으면 노트북이 원본 파일 세 개(`dataset.csv`, `labels.csv`, `names.csv`)를 찾습니다. 합성 데이터로는 분석 과정을 확인할 수 있으며, 실행 결과는 위 표와 달라집니다.

</details>
