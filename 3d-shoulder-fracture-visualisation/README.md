근위 상완골 골절의 3D 시각화
=================

*King’s College London · Biomedical Engineering*

정형외과 의사는 근위 상완골 골절 수술을 계획할 때 각 골편의 전위 방향과 회전 정도를 평가합니다. 하나의 골편이 여러 CT 단면에 걸쳐 나타나기 때문에, 골편이 많을수록 2차원 단면 영상만으로는 골편 간의 위치 관계를 입체적으로 파악하기 어렵습니다.

이러한 이슈를 해결하고자 시작한 BoneVoyage 프로젝트는 정형외과 의사의 수술 전 골절 평가를 돕는 의료 보조 기기 개발에 초점을 맞췄습니다. 의사는 CT 영상으로 재구성한 3D 모델에서 골편을 하나씩 분리하고 회전시켜 골절면을 여러 각도에서 관찰할 수 있습니다.

[BoneVoyage 프로젝트 포스터 (PDF)](./BoneVoyage-Poster.pdf)

## CT에서 3D 모델까지

3D Slicer에서 CT 영상을 골편별로 분할한 뒤, Blender에서 골절면의 형태를 보존하면서 각 골편의 표면을 다듬었습니다. Unity로 골편별 이동 및 회전 기능을 구현하고 Looking Glass 디스플레이와 연동했습니다. 의사는 별도의 헤드셋 없이도 시점을 바꿔 가며 골편의 상대적인 위치와 깊이를 확인할 수 있습니다.

## 영상 분할의 한계와 향후 검증

골편의 얇은 가장자리에서는 CT값이 분할 임계값보다 낮아 경계 일부가 누락됐습니다. 누락된 부분은 수동으로 보정했습니다.

시제품 개발에는 단일 케이스의 CT 영상을 사용했습니다. 향후에는 골절 양상이 다른 여러 케이스에 동일한 기준을 적용해 각 골편의 경계가 얼마나 정확하게 재현되는지 평가할 필요가 있습니다.

<details>
<summary>Read the project summary in English</summary>

Our team developed BoneVoyage, a prototype 3D visualisation system designed to help orthopaedic surgeons assess proximal humeral fractures before surgery. When a fracture involves multiple fragments, it can be difficult to judge their relative positions and orientations from 2D CT slices alone.

We segmented individual fragments in 3D Slicer, refined their surfaces in Blender and used Unity to let surgeons separate, move and rotate each fragment. A Looking Glass display provided a 3D view without a headset.

Thin fracture edges that fell below the segmentation threshold required manual correction. We built the prototype using CT data from a single case. Further testing across different fracture patterns is needed to assess how accurately the same segmentation criteria reproduce fragment boundaries.

</details>
