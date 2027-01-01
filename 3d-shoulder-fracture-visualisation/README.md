# BoneVoyage · Viewing a shoulder fracture in 3D

*Biomedical Engineering, King’s College London*

You can turn a broken bone through 360 degrees and still miss part of the fracture. Wherever two fragments touch, the surface between them stays hidden. In BoneVoyage, you can pick up one fragment and move it out of the way.

The prototype uses a CT scan from one patient with a proximal humerus fracture to explore how an orthopaedic surgeon might examine the injury before surgery.

[View the project poster (PDF)](./BoneVoyage-Poster.pdf)

## A closer look at one fragment

In the Unity viewer, you can turn the exposed fracture surface towards you and zoom in. On a Looking Glass display, you can also see how far one fragment sits in front of another without wearing a headset.

## Where the outline disappeared

The trickiest part of turning the scan into separate pieces was following the thin edges of the bone from one CT slice to the next. In 3D Slicer, a few of those edges fell below the segmentation threshold, leaving gaps in the outline. Filling them in by hand helped preserve the shape of each fracture surface before smoothing the model in Blender.

I’d be interested to see how much tracing a different fracture pattern would need with the same threshold. One scan can only tell you so much.

---

<details>
<summary><strong>한국어로 읽기</strong></summary>

## BoneVoyage · 근위 상완골 골절을 입체적으로 살펴보는 뷰어

*King’s College London 의공학 프로젝트*

골절된 뼈를 한 바퀴 돌려 봐도 끝내 보이지 않는 부분이 있습니다. 두 골편이 맞닿은 면입니다. BoneVoyage에서는 골편 하나를 골라 옆으로 옮기면 그 뒤에 가려져 있던 골절면이 드러납니다.

정형외과 의사가 수술 전에 골절 부위를 여러 각도에서 살펴볼 수 있도록 근위 상완골 골절 환자 한 명의 CT 영상으로 만든 시제품입니다.

[프로젝트 포스터 보기 (PDF)](./BoneVoyage-Poster.pdf)

### 골편 하나를 움직여 보면

Unity 뷰어에서 골편을 돌려 골절면이 정면을 향하게 한 뒤, 자세히 보고 싶은 부분을 확대할 수 있습니다. Looking Glass 디스플레이로 보면 헤드셋 없이도 어느 골편이 얼마나 앞에 있는지 가늠할 수 있습니다.

### CT에서 골편의 윤곽이 끊긴 곳

CT 단면을 한 장씩 넘기며 골편을 구분할 때 가장 까다로웠던 곳은 뼈가 얇아지는 가장자리였습니다. 일부는 3D Slicer에서 정한 기준값에 못 미쳐 윤곽이 중간에 끊겼습니다. 골절면의 모양이 달라지지 않도록 끊긴 부분을 손으로 다시 그려 넣은 뒤 Blender에서 표면을 다듬었습니다.

환자 한 명의 영상만으로는 판단하기 어려운 점도 남았습니다. 골절 양상이 달라져도 같은 기준값을 쓸 수 있을지, 그때는 손으로 얼마나 더 그려 넣어야 할지 다른 영상에서도 확인해 보고 싶습니다.

</details>
