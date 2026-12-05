export type ItemStatus = "Lost" | "Found" | "Claimed" | string;


export interface Item {
  id: number | string;
  name: string;
  category: string;
  description: string;
  location: string;
  status: ItemStatus;
  imageUrl?: string;

  reporterType?: string;
  reportedBy?: string;
  reporterId?: string;
  reporterDepartment?: string;
}

export interface Claim {
  id: number | string;
  itemId: number | string;
  itemName?: string;
  claimantType?: string;
  claimantName?: string;
  claimantId?: string;
  claimantDepartment?: string;
  contactInformation?: string;
  claimDescription?: string;
  status?: string;
  createdAt?: string;
}

export interface Activity {
  id?: number | string;
  action?: string;
  description?: string;
  timestamp?: string;
  date?: string;
}

export interface DashboardData {
  [key: string]: unknown;
}

export interface ApiResult<T> {
  ok: boolean;
  data?: T;
  message?: string;
}
