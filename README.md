# Minyoung Cha

**BEng in Biomedical Engineering · King’s College London**

[Portfolio in English ↗](https://annie16078.github.io/annie16078/) · [한국어 포트폴리오 ↗](https://annie16078.github.io/annie16078/?lang=ko)

What I enjoy most about working with data is turning an idea about how something works into a model I can test. When the predictions don’t match the measurements, I like to revisit my assumptions one at a time and see what explains the difference.

When I build a tool, I think about what someone might want to try with it. In a 3D viewer for shoulder fractures, rotating the entire model never revealed the surfaces where two bone fragments touched. I made it possible to pick up one fragment and move it aside, just as you would with a physical model.

## Research and projects

| Project | Overview |
| --- | --- |
| [**Targeted alpha therapy**](https://github.com/annie16078/annie16078/tree/main/dissertation)<br><sub>MATLAB · SimBiology</sub> | I built kinetic models in MATLAB SimBiology to study how a radioligand binds to receptors and enters tumour cells. I fitted the models to data from two cell lines, BON1+SSTR2 and AR42J, to estimate rate constants and derive time–activity curves for the cell membrane, cytoplasm and nucleus. |
| [**Indoor environment monitor**](https://github.com/annie16078/annie16078/tree/main/arduino-environment-monitor)<br><sub>Arduino Mega · C++</sub> | This monitor shows temperature, humidity, light and gas readings on a single display. I connected the sensors to an Arduino Mega and wrote the C++ code that logs readings and controls the warning light and fan. |
| [**BoneVoyage**](https://github.com/annie16078/annie16078/tree/main/3d-shoulder-fracture-visualisation)<br><sub>Unity · CT</sub> | BoneVoyage lets you examine a shoulder fracture in 3D before surgery. I built the controls in Unity so you can move and rotate individual bone fragments from a CT scan and zoom in on surfaces that were hidden. |
| [**Breast cancer recurrence**](https://github.com/annie16078/annie16078/tree/main/breast-cancer-recurrence-prediction)<br><sub>Python · scikit-learn</sub> | I built a Python notebook to compare four models for predicting breast cancer recurrence. Each model uses the same five folds of patient records so you can compare the types of errors they make. |
| [**Human Gill**](https://github.com/annie16078/annie16078/tree/main/human-gill-3d-printing)<br><sub>SolidWorks · Tinkercad · 3D printing</sub> | I used SolidWorks and Tinkercad to design water channels and gill openings for an anatomy exhibit. The 3D-printed rib cage and lungs show where the gills would sit and how water might flow through the chest. |

[Dissertation](https://github.com/annie16078/annie16078/blob/main/dissertation/Dissertation.pdf) · [Arduino code](https://github.com/annie16078/annie16078/blob/main/arduino-environment-monitor/MECH_Project.ino) · [BoneVoyage poster](https://github.com/annie16078/annie16078/blob/main/3d-shoulder-fracture-visualisation/BoneVoyage-Poster.pdf) · [Analysis notebook](https://github.com/annie16078/annie16078/blob/main/breast-cancer-recurrence-prediction/recurrence-prediction.ipynb) · [Printed models](https://github.com/annie16078/annie16078/blob/main/human-gill-3d-printing/printed-anatomical-models.jpg)

---

<details>
<summary><strong>한국어로 읽기</strong></summary>

## Minyoung Cha

**BEng in Biomedical Engineering · King’s College London**

[한국어 포트폴리오 ↗](https://annie16078.github.io/annie16078/?lang=ko) · [영문 포트폴리오 ↗](https://annie16078.github.io/annie16078/)

제가 데이터 분석과 컴퓨터 모델링을 좋아하는 이유는 머릿속으로 그려 본 과정을 코드로 옮겨 확인할 수 있기 때문입니다. 특히 모델의 예측과 실제 측정값이 어긋날 때, 처음에 세운 가정을 하나씩 바꿔 보며 그 이유를 찾는 데 재미를 느낍니다.

소프트웨어를 만들 때는 사용자가 화면 속에서 무엇을 직접 해 보고 싶을지 생각합니다. 어깨 골절을 보여 주는 3D 뷰어에서는 모형을 아무리 돌려도 두 뼛조각이 맞닿은 면이 보이지 않았습니다. 그래서 실제 모형을 손으로 다루듯 화면에서도 뼛조각 하나를 골라 옆으로 옮길 수 있게 했습니다.

### 연구 및 프로젝트

| 프로젝트 | 소개 |
| --- | --- |
| [**표적 알파 치료 연구**](https://github.com/annie16078/annie16078/tree/main/dissertation)<br><sub>MATLAB · SimBiology</sub> | MATLAB SimBiology로 방사성 리간드의 수용체 결합과 세포 내 이동을 설명하는 동역학 모델을 구축했습니다. 두 세포주의 실험값으로 속도 상수를 추정하고 세포막·세포질·핵의 시간별 방사능 곡선을 도출했습니다. |
| [**실내 환경 모니터링 장치**](https://github.com/annie16078/annie16078/tree/main/arduino-environment-monitor)<br><sub>Arduino Mega · C++</sub> | 실내 환경을 한 화면에서 확인하고 가스 센서값에 따라 자동으로 환기하는 장치입니다. Arduino Mega에 온습도 센서와 광저항, 가스 센서를 연결하고 C++로 팬 제어와 측정값 저장을 구현했습니다. |
| [**BoneVoyage**](https://github.com/annie16078/annie16078/tree/main/3d-shoulder-fracture-visualisation)<br><sub>Unity · CT</sub> | 환자의 CT 영상을 바탕으로 골절 부위를 3D로 재구성해 수술 전에 살펴볼 수 있도록 만든 뷰어입니다. Unity에서 골편을 하나씩 옮기고 돌려 서로 맞닿아 있던 골절면까지 확대해 볼 수 있게 했습니다. |
| [**유방암 재발 예측**](https://github.com/annie16078/annie16078/tree/main/breast-cancer-recurrence-prediction)<br><sub>Python · scikit-learn</sub> | Python과 scikit-learn으로 유방암 재발을 예측하는 네 가지 분류 모델을 구현했습니다. 같은 데이터로 5겹 교차검증을 거쳐 모델별 예측과 오분류 유형을 비교할 수 있는 노트북을 만들었습니다. |
| [**Human Gill**](https://github.com/annie16078/annie16078/tree/main/human-gill-3d-printing)<br><sub>SolidWorks · Tinkercad · 3D 프린팅</sub> | SolidWorks와 Tinkercad를 활용해 폐혈관을 따라 형성되는 유로와 늑골 사이의 아가미 개구부를 설계했습니다. 3D 프린팅을 통해 설계안을 실체화하고, 흉곽과 폐 모형에 물의 이동 경로를 색으로 구분해 표시했습니다. |

[졸업논문](https://github.com/annie16078/annie16078/blob/main/dissertation/Dissertation.pdf) · [Arduino 코드](https://github.com/annie16078/annie16078/blob/main/arduino-environment-monitor/MECH_Project.ino) · [BoneVoyage 포스터](https://github.com/annie16078/annie16078/blob/main/3d-shoulder-fracture-visualisation/BoneVoyage-Poster.pdf) · [분석 노트북](https://github.com/annie16078/annie16078/blob/main/breast-cancer-recurrence-prediction/recurrence-prediction.ipynb) · [모형 사진](https://github.com/annie16078/annie16078/blob/main/human-gill-3d-printing/printed-anatomical-models.jpg)

</details>
