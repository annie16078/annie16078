# Comparing four models for breast cancer recurrence

*Biomedical Engineering, King’s College London*

When I put the four models side by side, two of them landed on exactly the same accuracy. Logistic regression and random forest each got 151 of 198 records right. What I wanted to know next was how many of their mistakes were missed recurrences.

Of the 93 records marked as recurrences, logistic regression missed 24 and random forest missed 21. The difference went the other way for the 105 records with no recorded recurrence. Random forest raised three more false alarms, which explains the tie.

[Open the Python notebook and saved results](./recurrence-prediction.ipynb)

## What the two error columns mean

A false negative is a recorded recurrence that the model missed. A false positive is a record the model flagged as a recurrence when the label said otherwise. I included a simple baseline in the last row to show how often you’d be right if you always picked the more common label.

| Model | Accuracy | False negatives | False positives |
| --- | ---: | ---: | ---: |
| Logistic regression | 76.3% | 24 | 23 |
| Random forest | 76.3% | 21 | 26 |
| AdaBoost | 75.3% | 25 | 24 |
| Multilayer perceptron | 70.7% | 28 | 30 |
| Always predict no recurrence | 53.0% | 93 | 0 |

Random forest had the highest sensitivity (77.4%) and logistic regression the highest specificity (78.1%). Each test fold held only 39 or 40 records. Getting one more prediction right could move a fold’s accuracy by about 2.5 percentage points. For random forest, accuracy ranged from 66.7% to 85.0% across the five folds.

These figures come from cross-validation within the course dataset. The files give a recurrence label but no common follow-up period. These scores tell me how well the models classified the records, without saying how likely a recurrence is within any particular number of years.

![Sensitivity and specificity for the four classifiers](./model-comparison.png)

## Giving all four models the same test cases

In my first analysis I tested the neural network on a different split. I couldn’t tell how much of the difference in scores came from the models and how much came from the cases they happened to see. I rebuilt the PyTorch network in scikit-learn and used the same five stratified folds for all four models. Each record was held out once.

The course version of the Wisconsin Prognostic Breast Cancer dataset had 32 features, including measurements of cell nuclei, tumour size and the number of positive axillary lymph nodes. I kept all 32 for classification. The PCA results and ANOVA rankings in the notebook were for exploring the data. The first two principal components captured 56.2% of the variance, and the highest F-statistics were for `Worst Radius` (67.58) and `Worst Perimeter` (64.87).

- I tuned logistic regression, random forest and AdaBoost by three-fold cross-validation within each training fold. Wherever I standardised features, I calculated the mean and standard deviation on the relevant training partition only.
- For the neural network, I kept the three hidden layers of 32, 16 and 4 units. I trained a new network for 50 epochs on each training fold.

## Running the notebook

From this directory, run the commands below and select **Run All Cells** in JupyterLab.

```bash
python -m pip install -r requirements.txt
jupyter lab recurrence-prediction.ipynb
```

The notebook opens with saved results from the original records. I’ve left those records out of the repository. On a fresh checkout the notebook generates synthetic data, so you can run the code but the scores will change.

The presence of a `datasets/` directory, even an empty one, switches off the demo. That mode expects the three original files without headers (`dataset.csv`, `labels.csv` and `names.csv`).

---

<details>
<summary><strong>한국어로 읽기</strong></summary>

## 유방암 재발 예측 모델 4종 비교

*King’s College London 의공학 전공 프로젝트*

환자 기록 198건 중 로지스틱 회귀와 랜덤 포레스트가 맞힌 건수는 똑같이 151건이었습니다. 정확도만 보면 둘 다 76.3%입니다. 그렇다면 실제 재발을 놓친 건수도 같았을까요?

재발로 표시된 93건 중 로지스틱 회귀는 24건, 랜덤 포레스트는 21건을 놓쳤습니다. 비재발 105건에서는 반대로 랜덤 포레스트가 3건을 더 잘못 분류했습니다. 한쪽에서 더 맞힌 만큼 다른 쪽에서 더 틀린 셈입니다.

[Python 분석 코드와 저장된 실행 결과 보기](./recurrence-prediction.ipynb)

### 표에서 두 종류의 오류를 읽는 법

재발을 놓치면 ‘위음성’, 비재발을 재발로 잘못 분류하면 ‘위양성’입니다. 비재발 기록이 조금 더 많아서 전부 비재발로 답해도 절반 넘게 맞힐 수 있습니다. 맨 아래 줄은 이 경우와 네 모델을 비교할 수 있도록 넣었습니다.

| 모델 | 정확도 | 위음성(건) | 위양성(건) |
| --- | ---: | ---: | ---: |
| 로지스틱 회귀 | 76.3% | 24 | 23 |
| 랜덤 포레스트 | 76.3% | 21 | 26 |
| AdaBoost | 75.3% | 25 | 24 |
| 다층 퍼셉트론 | 70.7% | 28 | 30 |
| 모두 비재발로 예측한 경우 | 53.0% | 93 | 0 |

재발을 가장 잘 찾아낸 건 랜덤 포레스트(민감도 77.4%), 비재발을 가장 잘 구분한 건 로지스틱 회귀(특이도 78.1%)였습니다. 다만 한 번에 평가한 기록은 39~40건뿐입니다. 한 건만 달라져도 그 회차의 정확도가 약 2.5%포인트 움직입니다. 실제로 랜덤 포레스트의 정확도는 다섯 번의 평가에서 66.7%부터 85.0%까지 차이가 났습니다.

수업에서 받은 자료 안에서만 교차검증했고, 파일에는 공통 추적 기간이 명시돼 있지 않습니다. 따라서 여기서 예측한 것은 기록상의 재발 여부입니다. 치료 후 몇 년 안에 재발할 위험이 어느 정도인지는 이 결과로 알 수 없습니다.

![네 모델의 민감도와 특이도 비교](./model-comparison.png)

### 신경망을 다시 구현한 이유

처음 분석했을 때는 신경망만 학습용과 평가용 기록을 다르게 나눴습니다. 그러면 점수 차이가 모델 때문인지, 평가에 쓰인 사례가 달라서인지 구분하기 어렵습니다. 그래서 PyTorch로 작성했던 신경망을 scikit-learn으로 다시 구현하고 네 모델을 같은 기록으로 평가했습니다. 재발 비율을 비슷하게 유지하며 자료를 다섯 묶음으로 나눠, 모든 기록을 한 번씩 평가에 썼습니다.

수업에서 제공한 Wisconsin Prognostic Breast Cancer 자료에는 세포핵의 크기와 모양, 종양 크기, 전이가 확인된 액와 림프절 수 등 32개 변수가 들어 있습니다. 분류에는 32개를 모두 썼습니다. 노트북 앞부분의 주성분 분석과 분산분석은 자료의 특성을 살펴보기 위한 단계입니다. 처음 두 주성분이 전체 분산의 56.2%를 설명했고, F값이 가장 큰 변수는 `Worst Radius`(67.58)와 `Worst Perimeter`(64.87)였습니다.

- 로지스틱 회귀, 랜덤 포레스트, AdaBoost는 각 회차의 학습 자료 안에서 다시 3겹 교차검증을 거쳐 세부 설정을 정했습니다. 변수를 표준화할 때도 해당 단계의 학습 자료에서만 평균과 표준편차를 구했습니다.
- 신경망은 기존처럼 은닉층 세 개에 뉴런을 각각 32개, 16개, 4개씩 배치했습니다. 평가 묶음이 바뀔 때마다 모델을 새로 초기화해 학습 자료 전체를 50회씩 반복 학습했습니다.

### 노트북 실행 방법

이 프로젝트 폴더에서 아래 명령을 실행한 뒤 JupyterLab에서 **Run All Cells**를 선택합니다.

```bash
python -m pip install -r requirements.txt
jupyter lab recurrence-prediction.ipynb
```

노트북을 열면 원자료로 분석했을 때 저장해 둔 결과가 보입니다. 저장소에는 원자료가 없어서 그대로 실행하면 코드가 합성 데이터를 만듭니다. 같은 분석 과정을 따라갈 수 있지만 점수는 위 표와 달라집니다.

`datasets/` 폴더가 있으면 비어 있어도 원자료를 읽는 방식으로 바뀝니다. 이때는 열 제목이 없는 원본 파일 세 개(`dataset.csv`, `labels.csv`, `names.csv`)가 필요합니다.

</details>
