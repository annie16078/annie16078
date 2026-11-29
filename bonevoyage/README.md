# BoneVoyage · 근위 상완골 골절의 3D 시각화

*King’s College London · Biomedical Engineering · Group 12*

어깨 가까이에서 위팔뼈가 여러 조각으로 부러지면 CT 단면을 넘겨 보면서 각 조각이 어느 방향으로 돌아갔는지 머릿속으로 맞춰야 합니다. BoneVoyage는 이 조각들을 화면에서 직접 떼어 보고 돌려 볼 수 있도록 만든 팀 프로젝트입니다.

[프로젝트 포스터 보기 (PowerPoint)](./CA_Portfolio.pptx)

## CT에서 3D 모델까지

3D Slicer에서 CT 영상의 골절 조각을 하나씩 분할하고, Blender에서 골절면의 형태를 보존하면서 각 조각의 표면을 다듬었습니다. Unity에서는 조각을 개별적으로 이동하고 회전할 수 있게 했습니다. Looking Glass 디스플레이에서는 헤드셋을 쓰지 않고도 보는 각도를 바꿔 조각 사이의 깊이와 위치 관계를 살펴볼 수 있습니다.

가장 까다로웠던 부분은 얇은 골절면이었습니다. 영상의 밝기만으로 뼈를 구분하면 가장자리 일부가 빠져 수동으로 보정해야 했습니다. 한 건의 CT로 만든 시제품이라 다른 골절 형태에서도 같은 설정이 통하는지는 추가로 확인할 과제입니다.

<details>
<summary>Read the project summary in English</summary>

BoneVoyage is a team-built prototype for exploring proximal humeral fractures. We segmented individual bone fragments from CT in 3D Slicer, refined their surfaces in Blender and brought them into Unity so users could separate and rotate them. A Looking Glass display provided a glasses-free 3D view. Thin fracture edges required manual correction, and the prototype was developed from a single CT dataset.

</details>
