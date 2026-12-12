머신러닝을 이용한 유방암 재발 예측
==================================

*King’s College London · Biomedical Engineering*

유방암 치료 후 재발 여부를 예측할 때, 정확도가 같은 모델은 재발 사례도 같은 비율로 찾아낼까요? 세포핵의 형태, 종양의 크기, 암세포가 확인된 액와 림프절 수 등 32개 변수를 바탕으로 네 가지 분류 모델을 비교했습니다.

[Python 분석 코드와 실행 결과 보기](recurrence-prediction.ipynb)

## 정확도가 같아도 달라지는 예측 오류

로지스틱 회귀와 랜덤 포레스트는 모두 198건 중 151건을 정확히 분류했습니다. 재발 93건 중 랜덤 포레스트는 72건을, 로지스틱 회귀는 69건을 찾아냈습니다. 랜덤 포레스트가 재발을 3건 더 찾아냈지만, 비재발 사례를 재발로 잘못 분류한 경우도 3건 더 많았습니다.

| 모델 | 정확도 | 위음성 (재발 93건 중) | 위양성 (비재발 105건 중) |
| --- | ---: | ---: | ---: |
| 로지스틱 회귀 | 76.3% | 24건 | 23건 |
| 랜덤 포레스트 | 76.3% | 21건 | 26건 |
| AdaBoost | 75.3% | 25건 | 24건 |
| 다층 신경망 | 70.7% | 28건 | 30건 |
| 모든 사례를 비재발로 예측한 경우 | 53.0% | 93건 | 0건 |

아래 그래프는 실제 재발 사례를 찾아낸 비율인 민감도와 비재발 사례를 올바르게 분류한 비율인 특이도를 보여 줍니다.

![랜덤 포레스트의 민감도가 77.4%로 가장 높았고, 로지스틱 회귀의 특이도가 78.1%로 가장 높았습니다.](model-comparison.png)

## 분석과 검증

의공학 머신러닝 과제에서 작성한 코드를 바탕으로 검증 방식을 다시 설계했습니다. 주성분 분석 결과, 첫 두 주성분이 전체 분산의 56.2%를 설명했습니다. 각 변수와 재발 여부의 연관성을 F-점수로 비교한 결과, 세포핵의 반지름과 둘레에 관한 두 지표가 가장 높은 점수를 보였습니다. 모델 학습에는 32개 변수를 모두 사용했습니다.

재발과 비재발의 비율을 유지하면서 데이터를 다섯 그룹으로 나눴습니다. 매번 한 그룹을 평가용으로 남겨 두고, 나머지 네 그룹 안에서만 표준화에 필요한 통계량을 계산하고 모델 설정을 조정했습니다. 신경망은 기존 PyTorch 모델의 은닉층 구조를 유지해 scikit-learn으로 다시 구현하고, 설정을 고정해 같은 평가 사례에 적용했습니다.

이 결과는 수업용 데이터 198건에서 얻은 내부 검증 결과입니다. 재발까지의 기간과 추적 관찰 기간은 제공된 파일에서 확인할 수 없어, 기록된 재발 여부만 예측했습니다.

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

노트북에 저장된 표와 그래프는 수업용 원본 데이터로 계산했습니다. 공개본은 개별 기록을 제외하고, `datasets/` 폴더가 없으면 합성 데이터로 실행되도록 구성했습니다. 이때 출력되는 `Synthetic demo` 결과는 위 표의 수치와 다릅니다. 원본 파일을 보유한 경우 `datasets/`에 `dataset.csv`, `labels.csv`, `names.csv`를 넣으면 같은 분석을 재현할 수 있습니다.
